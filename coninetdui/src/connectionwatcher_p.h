#ifndef CONNECTIONWATCHER_P_H
#define CONNECTIONWATCHER_P_H

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include "internetaccesspoint.h"

class QByteArray;
class QDBusServiceWatcher;

namespace ConnUi {

class ConnectionWatcher;
class DBusDispatcher;

class ConnectionWatcherPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit ConnectionWatcherPrivate(ConnectionWatcher *);
    virtual ~ConnectionWatcherPrivate();

public slots:
    void sendStateRequest();

private slots:
    void serviceOwnerChanged(const QString &serviceName, const QString &oldOwner, const QString &newOwner);
    void signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args);
    void callReply(const QString &method, const QList<QVariant> &args, const QString &error);
    void stateSignal(const QString &serviceType, uint serviceAttrs, const QString &serviceId, const QString &networkType, uint networkAttrs, const QByteArray &networkId, const QString &error, uint state);

public:
    ConnectionWatcher *q_ptr;    // 0x8
    InternetAccessPoint iap;    // 0xc
    DBusDispatcher *dispatcher;    // 0x18
    QDBusServiceWatcher *serviceWatcher;    // 0x1c
};

}

#endif
