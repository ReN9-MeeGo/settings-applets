#include "ssidscanningprocess.h"
#include "ssidscanningprocess_p.h"
#include <dbusdispatcher.h>
#include <inetsettingsmodel.h>
#include <simplenotification.h>
#include <QDebug>
#include <QTimer>

namespace ConnUi {

static const int MaximumAttempts = 5;
static const int ScanInterval = 1500;
static const int ScanResultSize = 5;    // values of one network in the signal

SSIDScanningProcess::SSIDScanningProcess(QObject *parent)
    : QObject(parent),
      d_ptr(new SSIDScanningProcessPrivate(this))
{
}

SSIDScanningProcess::~SSIDScanningProcess()
{
}

bool SSIDScanningProcess::start(QString ssid)
{
    if (d_ptr->running) {
        return false;
    }
    d_ptr->ssid = ssid;
    d_ptr->sendScanRequest();
    return true;
}

SSIDScanningProcessPrivate::SSIDScanningProcessPrivate(SSIDScanningProcess *q)
    : QObject(q),
      q_ptr(q),
      dispatcher(0),
      timer(0),
      attempts(0),
      running(false)
{
}

SSIDScanningProcessPrivate::~SSIDScanningProcessPrivate()
{
    delete dispatcher;
}

void SSIDScanningProcessPrivate::sendScanRequest()
{
    running = true;
    if (attempts >= MaximumAttempts) {
        if (timer) {
            timer->stop();
            delete timer;
            timer = 0;
        }
        attempts = 0;
        return;
    }
    if (!dispatcher) {
        dispatcher = new DBusDispatcher("com.nokia.wlancond", "/com/nokia/wlancond/request",
                                        "com.nokia.wlancond.request", "/com/nokia/wlancond/signal");
        connect(dispatcher, SIGNAL(callReply(const QString&, const QList<QVariant>&, const QString&)),
                this, SLOT(callReply(const QString&, const QList<QVariant>&, const QString&)));
        connect(dispatcher, SIGNAL(signalReceived(const QString&, const QString&, const QList<QVariant>&)),
                this, SLOT(signalReceived(const QString&, const QString&, const QList<QVariant>&)));
    }
    if (!timer) {
        attempts = 0;
        timer = new QTimer(this);
        connect(timer, SIGNAL(timeout()), this, SLOT(sendScanRequest()));
        timer->start(ScanInterval);
    }
    InetSettingsModel settings;
    int powerLevel = settings.wlanTxPower() == InetSettingsModel::TxPower10mw ? 4 : 8;
    QByteArray name = ssid.toAscii();
    name.append('\0');
    if (!dispatcher->callAsynchronous("scan", powerLevel, name)) {
        running = false;
        qWarning("Couldn't send scan request");
        emit q_ptr->error("Couldn't send scan request");
    }
    ++attempts;
}

void SSIDScanningProcessPrivate::signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args)
{
    if (interface == "com.nokia.wlancond.signal" && signal == "scan_results") {
        int count = args[0].toInt();
        for (int i = 0; i < count; ++i) {
            int index = 1 + i * ScanResultSize;
            QString foundSsid;
            QString foundBssid;
            foundSsid = args[index].toString();
            foundBssid = args[index + 1].toString();
            args[index + 2].toInt();
            args[index + 3].toUInt();
            uint capabilities = args[index + 4].toUInt();
            if (foundSsid == ssid) {
                emit q_ptr->found(capabilities);
                running = false;
                return;
            }
        }
        SimpleNotification::show("x-nokia.internet", QString(), qtTrId("qtn_conn_error_ssid_not_found"), QString());
        qWarning() << "Unable to find the given SSID" << ssid;
        emit q_ptr->error("Unable to find the given SSID");
        running = false;
    }
}

void SSIDScanningProcessPrivate::callReply(const QString &, const QList<QVariant> &, const QString &err)
{
    if (timer) {
        timer->stop();
        delete timer;
        timer = 0;
    }
    attempts = MaximumAttempts;
    if (!err.isEmpty()) {
        emit q_ptr->error(err);
        running = false;
    }
}

}
