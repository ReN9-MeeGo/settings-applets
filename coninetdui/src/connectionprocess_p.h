#ifndef CONNECTIONPROCESS_P_H
#define CONNECTIONPROCESS_P_H

#include <QList>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariant>
#include "internetaccesspoint.h"
#include "internetaccesspointfactory.h"

namespace ConnUi {

class ConnectionProcess;
class ConnectionWatcher;
class DBusDispatcher;
class ScanResult;
class ScanResultProvider;

class ConnectionProcessPrivate : public QObject    // sizeof 0x60
{
    Q_OBJECT

public:
    ConnectionProcessPrivate(ConnectionProcess *, QList<InternetAccessPoint> const &);
    ConnectionProcessPrivate(ConnectionProcess *, const InternetAccessPoint &);
    virtual ~ConnectionProcessPrivate();

private slots:
    void init();
    void callReply(const QString &method, const QList<QVariant> &args, const QString &err);
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);
    void watcherConnecting(const InternetAccessPoint &iap);
    void watcherConnected(const InternetAccessPoint &iap);
    void watcherDisconnected(const InternetAccessPoint &iap);
    void watcherTimeout();
    void scanResultUpdated(const ScanResult &result);
    void scanError();
    void scanTimeout();

public:
    void connect();
    void appendIap(const InternetAccessPoint &);
    void startConnecting();
    void scanIap(const InternetAccessPoint &);

private:
    ConnectionProcess *q_ptr;
    QList<InternetAccessPoint> iaps;
    DBusDispatcher *dispatcher;
    bool connecting;
    int replies;
    QList<QVariant> configurations;
    bool temporary;
    ConnectionWatcher *watcher;
    QTimer watcherTimer;
    QTimer *scanTimer;
    InternetAccessPoint currentIap;
    InternetAccessPointFactory factory;
    ScanResultProvider *scanner;
};

}

#endif
