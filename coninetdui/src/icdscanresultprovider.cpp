#include "icdscanresultprovider.h"
#include <icd/dbus_api.h>
#include <QStringList>

namespace ConnUi {

static const int SCAN_TIMEOUT = 30000;

void IcdScanResultProvider::signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args)
{
    if (interface != ICD_DBUS_API_INTERFACE || signal != ICD_DBUS_API_SCAN_SIG) {
        return;
    }

    uint status = args.at(0).toUInt();
    ScanResult result(args);
    if (status == ICD_SCAN_NEW || status == ICD_SCAN_UPDATE) {
        if (completedTypes.contains(result.networkType())) {
            // the next round of this network type
            emit started();
            completedTypes.remove(result.networkType());
        }
        emit resultUpdated(result);
    } else if (status == ICD_SCAN_EXPIRE) {
        emit resultExpired(result);
    } else if (status == ICD_SCAN_COMPLETE) {
        completedTypes.insert(result.networkType());
        checkScanCompleted();
    }
}

void IcdScanResultProvider::callReply(const QString &method, const QList<QVariant> &args, const QString &err)
{
    if (ICD_DBUS_API_SCAN_REQ == method) {
        if (err.isEmpty()) {
            scannedTypes.clear();
            foreach (QString type, args.at(0).toStringList()) {
                scannedTypes.insert(type);
            }
            checkScanCompleted();
        } else {
            emit error();
            emit completed();
        }
    } else if (method == ICD_DBUS_API_SCAN_CANCEL) {
        emit completed();
    }
}

void IcdScanResultProvider::scanStarted()
{
    if ((networkType.isEmpty() && !dispatcher.callAsynchronous(ICD_DBUS_API_SCAN_REQ, uint(ICD_SCAN_REQUEST_ACTIVE)))
        || (!networkType.isEmpty() && !dispatcher.callAsynchronous(ICD_DBUS_API_SCAN_REQ, uint(ICD_SCAN_REQUEST_ACTIVE),
                                                                    QStringList() << networkType))) {
        emit error();
    } else {
        timer.setInterval(SCAN_TIMEOUT);
        timer.setSingleShot(true);
        timer.start();
        emit started();
    }
}

IcdScanResultProvider::IcdScanResultProvider(const QString &type, QObject *parent)
    : ScanResultProvider(parent),
      dispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE),
      networkType(type)
{
    init();
}

IcdScanResultProvider::~IcdScanResultProvider()
{
}

void IcdScanResultProvider::scanStopped()
{
    dispatcher.call(ICD_DBUS_API_SCAN_CANCEL);
    timer.stop();
    emit completed();
}

IcdScanResultProvider::IcdScanResultProvider(QObject *parent)
    : ScanResultProvider(parent),
      dispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE)
{
    init();
}

void IcdScanResultProvider::scanTimeout()
{
    qWarning("ICd2 scan taking too long - ending scan");
    completedTypes = scannedTypes;
    checkScanCompleted();
}

void IcdScanResultProvider::init()
{
    connect(&dispatcher, SIGNAL(signalReceived(QString, QString, QList<QVariant>)),
            this, SLOT(signalReceived(QString, QString, QList<QVariant>)));
    connect(&dispatcher, SIGNAL(callReply(QString, QList<QVariant>, QString)),
            this, SLOT(callReply(QString, QList<QVariant>, QString)));
    connect(&timer, SIGNAL(timeout()), this, SLOT(scanTimeout()));
}

void IcdScanResultProvider::checkScanCompleted()
{
    if (completedTypes == scannedTypes) {
        timer.stop();
        emit completed();
    }
}

}
