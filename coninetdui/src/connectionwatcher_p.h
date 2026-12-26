#ifndef CONNECTIONWATCHER_P_H
#define CONNECTIONWATCHER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>

class QByteArray;

namespace ConnUi {

class ConnectionWatcher;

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

private:
    // members: see notes
};

}

#endif
