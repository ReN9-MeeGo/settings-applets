#include "connectionprocess_p.h"
#include "connectionprocess.h"
#include "connectionwatcher.h"
#include "icdscanresultprovider.h"
#include "scanresult.h"
#include <dbusdispatcher.h>
#include <simplenotification.h>
#include <icd/dbus_api.h>

namespace ConnUi {

static const int SCAN_TIMEOUT = 20000;
static const int WATCHER_TIMEOUT = 10000;

void ConnectionProcessPrivate::callReply(const QString &, const QList<QVariant> &, const QString &err)
{
    if (!err.isEmpty()) {
        emit q_ptr->error(err);
        connecting = false;
    }
}

void ConnectionProcessPrivate::watcherConnected(const InternetAccessPoint &iap)
{
    if (iap == currentIap) {
        connecting = false;
        watcher->deleteLater();
        watcher = 0;
        emit q_ptr->finished();
    }
}

void ConnectionProcessPrivate::watcherConnecting(const InternetAccessPoint &iap)
{
    if (watcherTimer.isActive()) {
        currentIap = iap;
        watcherTimer.stop();
    }
}

void ConnectionProcessPrivate::init()
{
    QObject::connect(&watcherTimer, SIGNAL(timeout()), this, SLOT(watcherTimeout()));
    watcherTimer.setSingleShot(true);
}

ConnectionProcessPrivate::~ConnectionProcessPrivate()
{
    delete watcher;
    delete dispatcher;
}

void ConnectionProcessPrivate::scanIap(const InternetAccessPoint &iap)
{
    if (!scanner) {
        scanner = new IcdScanResultProvider(iap.type(), this);
        QObject::connect(scanner, SIGNAL(error()), this, SLOT(scanError()));
        QObject::connect(scanner, SIGNAL(resultUpdated(ScanResult)), this, SLOT(scanResultUpdated(ScanResult)));
    }
    if (!scanTimer) {
        scanTimer = new QTimer(this);
        scanTimer->setSingleShot(true);
        QObject::connect(scanTimer, SIGNAL(timeout()), this, SLOT(scanTimeout()));
    }
    scanTimer->start(SCAN_TIMEOUT);
    scanner->start();
}

void ConnectionProcessPrivate::scanTimeout()
{
    qWarning("Scan timeout in connection process");
    scanner->stop();
    SimpleNotification::show("x-nokia.internet", QString(), qtTrId("qtn_conn_error_ic_failed"));
    emit q_ptr->error("AP not found in scan");
}

void ConnectionProcessPrivate::scanError()
{
    qWarning("Scan error in connection process");
    scanner->stop();
    emit q_ptr->error("");
}

void ConnectionProcessPrivate::watcherTimeout()
{
    if (watcher) {
        connecting = false;
        watcher->deleteLater();
        watcher = 0;
        emit q_ptr->error("");
    }
}

void ConnectionProcessPrivate::watcherDisconnected(const InternetAccessPoint &iap)
{
    if (iap == currentIap) {
        connecting = false;
        watcher->deleteLater();
        watcher = 0;
        emit q_ptr->error("");
    }
}

void ConnectionProcessPrivate::startConnecting()
{
    if (!dispatcher) {
        dispatcher = new DBusDispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE);
        QObject::connect(dispatcher, SIGNAL(callReply(QString, QList<QVariant>, QString)),
                         this, SLOT(callReply(QString, QList<QVariant>, QString)));
        QObject::connect(dispatcher, SIGNAL(signalReceived(QString, QString, QList<QVariant>)),
                         this, SLOT(signalReceived(QString, QString, QList<QVariant>)));
    }
    if (!dispatcher->callAsynchronous(ICD_DBUS_API_CONNECT_REQ, QVariant(uint(ICD_CONNECTION_FLAG_UI_EVENT)), QVariant(configurations))) {
        connecting = false;
        emit q_ptr->error("Couldn't send connect request");
    }
}

void ConnectionProcessPrivate::appendIap(const InternetAccessPoint &newIap)
{
    iaps.append(newIap);
    InternetAccessPoint &iap = iaps.last();
    if (iap.isValid() && factory.configureForConnection(&iap)) {
        configurations.append(QVariant(iap.data()));
    }
    if (!temporary) {
        QVariant value = iap.property("temporary");
        if (value.isValid() && value.toBool()) {
            temporary = true;
        }
    }
}

ConnectionProcessPrivate::ConnectionProcessPrivate(ConnectionProcess *q, QList<InternetAccessPoint> const &list)
    : QObject(0),
      q_ptr(q),
      dispatcher(0),
      connecting(false),
      replies(0),
      temporary(false),
      watcher(0),
      scanTimer(0),
      factory(0),
      scanner(0)
{
    foreach (const InternetAccessPoint &iap, list) {
        appendIap(iap);
    }
    init();
}

ConnectionProcessPrivate::ConnectionProcessPrivate(ConnectionProcess *q, const InternetAccessPoint &iap)
    : QObject(0),
      q_ptr(q),
      dispatcher(0),
      connecting(false),
      replies(0),
      temporary(false),
      watcher(0),
      scanTimer(0),
      factory(0),
      scanner(0)
{
    if (iap.isValid()) {
        appendIap(iap);
    }
    init();
}

void ConnectionProcessPrivate::connect()
{
    if (connecting) {
        qWarning("Already in progress");
        emit q_ptr->error("Already connecting");
        return;
    }
    if (watcher) {
        delete watcher;
        watcher = 0;
    }
    replies = 0;
    connecting = true;
    if (configurations.isEmpty()) {
        qWarning("No valid IAPs to connect");
        emit q_ptr->error("No valid IAPs");
        return;
    }
    if (iaps.size() == 1 && iaps[0].type() == "GPRS") {
        // the data of a mobile network has to come from a scan
        configurations = QList<QVariant>();
        scanIap(iaps[0]);
    } else {
        startConnecting();
    }
}

void ConnectionProcessPrivate::scanResultUpdated(const ScanResult &result)
{
    QByteArray id = result.id();
    if (iaps[0].id() == id) {
        InternetAccessPointFactory factory;
        iaps.removeAll(iaps[0]);
        InternetAccessPoint iap = factory.create(result);
        appendIap(iap);
        scanTimer->stop();
        scanner->stop();
        startConnecting();
    }
}

void ConnectionProcessPrivate::signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args)
{
    if (interface == ICD_DBUS_API_INTERFACE && signal == ICD_DBUS_API_CONNECT_SIG) {
        replies++;
        if (args.at(6).toUInt() == ICD_CONNECTION_SUCCESSFUL) {
            connecting = false;
            emit q_ptr->finished();
        } else if (replies == configurations.size()) {
            if (temporary) {
                // a temporary access point gets a new id: wait for the state signals
                watcher = new ConnectionWatcher(0);
                QObject::connect(watcher, SIGNAL(connecting(InternetAccessPoint)),
                                 this, SLOT(watcherConnecting(InternetAccessPoint)));
                QObject::connect(watcher, SIGNAL(connected(InternetAccessPoint)),
                                 this, SLOT(watcherConnected(InternetAccessPoint)));
                QObject::connect(watcher, SIGNAL(disconnected(InternetAccessPoint)),
                                 this, SLOT(watcherDisconnected(InternetAccessPoint)));
                watcherTimer.start(WATCHER_TIMEOUT);
            } else {
                connecting = false;
                emit q_ptr->error("");
            }
        }
    }
}

}
