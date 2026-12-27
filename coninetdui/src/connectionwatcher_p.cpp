// objdiff-rename: T.* T.clone0
#include "connectionwatcher_p.h"
#include "connectionwatcher.h"
#include "dbusdispatcher.h"
#include "internetaccesspointfactory.h"
#include "scanresult.h"
#include <icd/dbus_api.h>
#include <QDBusConnection>
#include <QDBusServiceWatcher>
#include <QTimer>

namespace ConnUi {

void ConnectionWatcherPrivate::stateSignal(const QString &serviceType, uint serviceAttrs, const QString &serviceId,
                                           const QString &networkType, uint networkAttrs, const QByteArray &networkId,
                                           const QString &error, uint state)
{
    Q_UNUSED(error);
#ifdef NON_MATCHING
    if (!q_ptr)
        return;
#endif

    QList<QVariant> configuration;
    configuration << serviceType;
    configuration << serviceAttrs;
    configuration << serviceId;
    configuration << networkType;
    configuration << networkAttrs;
    configuration << networkId;
    ScanResult result(configuration);
    if (iap.isValid() && QString::fromAscii(result.id()) != iap.id()) {
        return;
    }

    InternetAccessPoint current;
    if (result.isSaved() || !result.serviceType().isEmpty()) {
        InternetAccessPointFactory factory;
        current = factory.create(result);
    } else {
        current.setData(configuration);
    }

    switch (state) {
    case ICD_STATE_CONNECTED:
        emit q_ptr->connected(current);
        break;
    case ICD_STATE_CONNECTING:
        emit q_ptr->connecting(current);
        break;
    case ICD_STATE_DISCONNECTING:
        emit q_ptr->disconnecting(current);
        break;
    case ICD_STATE_DISCONNECTED:
        emit q_ptr->disconnected(current);
        break;
    }
}

void ConnectionWatcherPrivate::callReply(const QString &method, const QList<QVariant> &args, const QString &error)
{
    Q_UNUSED(args);

    if (method == ICD_DBUS_API_STATE_REQ) {
        if (!error.isEmpty()) {
            qWarning("ConnectionWatcher error when sending %s: %s", ICD_DBUS_API_STATE_REQ, error.toUtf8().constData());
        }
    }
}

ConnectionWatcherPrivate::ConnectionWatcherPrivate(ConnectionWatcher *watcher)
    : QObject(watcher),
      q_ptr(watcher)
{
    dispatcher = new DBusDispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE, this);
    connect(dispatcher, SIGNAL(signalReceived(QString,QString,QList<QVariant>)),
            this, SLOT(signalReceived(QString,QString,QList<QVariant>)));
    connect(dispatcher, SIGNAL(callReply(QString,QList<QVariant>,QString)),
            this, SLOT(callReply(QString,QList<QVariant>,QString)));

    if (!QDBusConnection::systemBus().connect(QString(), ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE, ICD_DBUS_API_STATE_SIG,
                                              "sussuaysu", this,
                                              SLOT(stateSignal(QString,uint,QString,QString,uint,QByteArray,QString,uint)))) {
        qWarning("Unable to connect state signal handler!");
    }

    serviceWatcher = new QDBusServiceWatcher(ICD_DBUS_API_INTERFACE, QDBusConnection::systemBus(),
                                             QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(serviceWatcher, SIGNAL(serviceOwnerChanged(QString,QString,QString)),
            this, SLOT(serviceOwnerChanged(QString,QString,QString)), Qt::QueuedConnection);
    QTimer::singleShot(0, this, SLOT(sendStateRequest()));
}

ConnectionWatcherPrivate::~ConnectionWatcherPrivate()
{
    QDBusConnection::systemBus().disconnect(QString(), ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE, ICD_DBUS_API_STATE_SIG,
                                            this,
                                            SLOT(stateSignal(QString,uint,QString,QString,uint,QByteArray,QString,uint)));
    dispatcher->disconnect();
}

void ConnectionWatcherPrivate::serviceOwnerChanged(const QString &serviceName, const QString &oldOwner, const QString &newOwner)
{
    Q_UNUSED(oldOwner);

    if (serviceName == ICD_DBUS_API_INTERFACE) {
        if (!newOwner.isEmpty()) {
            sendStateRequest();
        } else if (q_ptr) {
            emit q_ptr->disconnected(InternetAccessPoint());
        }
    }
}

void ConnectionWatcherPrivate::sendStateRequest()
{
    dispatcher->callAsynchronous(ICD_DBUS_API_STATE_REQ, uint(ICD_CONNECTION_FLAG_UI_EVENT));
}

// NONMATCHING: r4 and r5 are swapped
void ConnectionWatcherPrivate::signalReceived(const QString &interface, const QString &signal, const QList<QVariant> &args)
{
    if (interface == ICD_DBUS_API_INTERFACE && signal == ICD_DBUS_API_STATE_SIG) {
        if (args.size() == 2) {
            return;
        }
        if (args.size() == 1) {
            emit q_ptr->disconnected(InternetAccessPoint());
            return;
        }
        if (args.size() != 8) {
            qWarning("State signal from ICd2 contained wrong number of arguments: %d", args.size());
            return;
        }
        stateSignal(args.at(0).toString(), args.at(1).toUInt(), args.at(2).toString(), args.at(3).toString(),
                    args.at(4).toUInt(), args.at(5).toByteArray(), args.at(6).toString(), args.at(7).toUInt());
    }
}

}
