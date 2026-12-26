#ifndef CONNECTIONPROCESS_P_H
#define CONNECTIONPROCESS_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include "internetaccesspoint.h"

namespace ConnUi {

class ConnectionProcess;
class ScanResult;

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
    void connect();    // ?
    void appendIap(const InternetAccessPoint &);    // ?
    void startConnecting();    // ?
    void scanIap(const InternetAccessPoint &);    // ?

private:
    // members: see notes
};

}

#endif
