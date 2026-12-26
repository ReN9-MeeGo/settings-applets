#include "bluetoothobexagent.h"
#include "bluetoothobexagent_p.h"
#include "bluetoothtransfertracker.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDBusServiceWatcher>
#include <QDebug>
#include <QFileInfo>
#include <QStringBuilder>
#include <QUuid>
#include <mimetyperesolver.h>

namespace ConnUi {

void BluetoothObexAgent::registerToObexService()
{
    Q_D(BluetoothObexAgent);

    QDBusServiceWatcher *watcher = new QDBusServiceWatcher("org.openobex", QDBusConnection::sessionBus());
    watcher->setParent(this);
    connect(watcher, SIGNAL(serviceRegistered(QString)), d, SLOT(obexServiceRegistered(QString)));
    connect(watcher, SIGNAL(serviceUnregistered(QString)), d, SLOT(obexServiceUnregistered(QString)));

    if (QDBusConnection::sessionBus().interface()->isServiceRegistered("org.openobex")) {
        d->obexServiceRegistered("org.openobex");
    } else {
        d->obexServiceUnregistered("org.openobex");
    }
}

void BluetoothObexAgentPrivate::obexServiceRegistered(const QString &service)
{
    Q_Q(BluetoothObexAgent);

    if (service == "org.openobex") {
        delete obexManager;
        obexManager = new QDBusInterface("org.openobex", "/", "org.openobex.Manager", QDBusConnection::sessionBus());
        if (obexManager->isValid()) {
            QDBusReply<void> reply = obexManager->call("RegisterAgent", qVariantFromValue(QDBusObjectPath(q->path())));
            if (!reply.isValid()) {
                qWarning() << "BluetoothObexAgentPrivate: dbus error: " << reply.error();
            } else {
                emit q->serviceRegistered();
            }
        } else {
            qWarning("BluetoothObexAgentPrivate: obexManager is not valid!");
        }
    }
}

BluetoothObexAgentPrivate::~BluetoothObexAgentPrivate()
{
    Q_Q(BluetoothObexAgent);

    if (obexManager) {
        QDBusObjectPath agentPath(q->path());
        QDBusReply<void> reply = obexManager->call("UnregisterAgent", qVariantFromValue(agentPath));
        if (!reply.isValid()) {
            qWarning() << "BluetoothObexAgentPrivate: DBus error when unregistering obexd agent:" << reply.error();
        }
    }
}

QString BluetoothObexAgentPrivate::Authorize(const QDBusObjectPath &transfer, const QString &btAddress, const QString &name, const QString &type, int length, int time, const QDBusMessage &dbusMessage)
{
    Q_Q(BluetoothObexAgent);

    QString fileType = type;
    if (fileType.isEmpty()) {
        fileType = MimeTypeResolver::mimeTypeForFilePath(name);
    }
    fileName = uniqueFileName(name, fileType);
    remoteDeviceAddress = btAddress;
    dbusMessage.setDelayedReply(true);
    requests.insert(transfer, dbusMessage);
    transfers.append(transfer.path());
    currentTransfer = transfer;
    canceled = false;
    emit q->authorizationRequested(transfer.path(), fileName, fileType, length, time);
    return QString();
}

void BluetoothObexAgentPrivate::Complete(const QDBusObjectPath &transfer)
{
    Q_Q(BluetoothObexAgent);

    removeTransfer(transfer);
    emit q->complete(transfer.path());
}

void BluetoothObexAgentPrivate::Error(const QDBusObjectPath &transfer, const QString &message)
{
    Q_Q(BluetoothObexAgent);

    removeTransfer(transfer);
    emit q->error(transfer.path(), message);
}

void BluetoothObexAgentPrivate::transferCompleted(const QDBusObjectPath &transfer, bool success)
{
    Q_Q(BluetoothObexAgent);

    QDBusConnection::sessionBus().disconnect("", transfer.path(), "org.openobex.Transfer", "Progress", "ii", this, SLOT(transferProgress(int, int)));
    removeTransfer(transfer);
    if (success) {
        emit q->complete(transfer.path());
    } else if (canceled) {
        emit q->error(transfer.path(), "Transfer canceled");
    } else {
        emit q->error(transfer.path(), "Transfer completed unsuccessfully");
    }
}

void BluetoothObexAgentPrivate::obexServiceUnregistered(const QString &service)
{
    Q_Q(BluetoothObexAgent);

    if (service == "org.openobex") {
        if (!currentTransfer.path().isEmpty()) {
            emit q->error(currentTransfer.path(), "");
            removeTransfer(currentTransfer);
        }
        emit q->serviceUnregistered();

        QDBusReply<void> reply = QDBusConnection::sessionBus().interface()->startService("org.openobex");
        if (!reply.isValid()) {
            qWarning("BluetoothObexAgentPrivate: Unable to start service %s", "org.openobex");
        }
    }
}

void BluetoothObexAgent::rejectTransfer(const QString &transfer)
{
    Q_D(BluetoothObexAgent);

    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d->requests.take(transferPath);
    if (request.type() != QDBusMessage::InvalidMessage) {
        QDBusMessage reply = request.createErrorReply("org.openobex.Error.Rejected", "");
        QDBusConnection::sessionBus().send(reply);
        d->removeTransfer(transferPath);
    } else {
        qWarning("Invalid request for transfer '%s'", transfer.toUtf8().constData());
    }
}

void BluetoothObexAgent::cancelTransfer(const QString &transfer)
{
    Q_D(BluetoothObexAgent);

    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d->requests.take(transferPath);
    if (request.type() != QDBusMessage::InvalidMessage) {
        QDBusMessage reply = request.createErrorReply("org.openobex.Error.Canceled", "");
        QDBusConnection::sessionBus().send(reply);
        d->removeTransfer(transferPath);
    } else {
        d->canceled = true;
        QDBusInterface interface(d->transfers.contains(transfer) ? "org.openobex" : "org.openobex.client", transfer, "org.openobex.Transfer", QDBusConnection::sessionBus());
        QDBusReply<void> reply = interface.call("Cancel");
        if (!reply.isValid()) {
            qWarning("%s returned error '%s': %s", "Cancel", reply.error().name().toUtf8().data(), reply.error().message().toUtf8().data());
        }
    }
}

void BluetoothObexAgentPrivate::removeTransfer(const QDBusObjectPath &transfer)
{
    requests.remove(transfer);
    properties.remove(transfer);
    transfers.removeAll(transfer.path());
    remoteDeviceAddress.clear();
    fileName.clear();
    mimeType.clear();
    currentTransfer.setPath("");
}

void BluetoothObexAgent::authorizeTransfer(const QString &transfer, const QString &fileName)
{
    Q_D(BluetoothObexAgent);

    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d->requests.take(transferPath);
    if (request.type() != QDBusMessage::InvalidMessage) {
        QDBusMessage reply = request.createReply();
        reply << fileName;
        QDBusConnection::sessionBus().send(reply);
        d->properties.remove(transferPath);
        d->requests.remove(transferPath);
    } else {
        qWarning("Invalid request for transfer '%s'", transfer.toUtf8().constData());
    }
}

QString BluetoothObexAgentPrivate::Request(const QDBusObjectPath &transfer, const QDBusMessage &dbusMessage)
{
    Q_Q(BluetoothObexAgent);

    QString name = transferProperty(transfer, "Filename").toString();
    qulonglong size = transferProperty(transfer, "Size").toULongLong();
    dbusMessage.setDelayedReply(true);
    requests.insert(transfer, dbusMessage);
    emit q->authorizationRequested(transfer.path(), name, "", size, 0);
    return QString();
}

void BluetoothObexAgentPrivate::Progress(const QDBusObjectPath &transfer, qulonglong transferred)
{
    Q_Q(BluetoothObexAgent);

    qulonglong size = transferProperty(transfer, "Size").toULongLong();
    emit q->progress(transfer.path(), transferred, size);
}

QVariant BluetoothObexAgentPrivate::transferProperty(const QDBusObjectPath &transfer, const QString &name)
{
    QMap<QString, QVariant> values = properties[transfer];
    if (values.isEmpty()) {
        QDBusInterface interface("org.openobex.client", transfer.path(), "org.openobex.Transfer", QDBusConnection::sessionBus());
        if (!interface.isValid()) {
            qWarning("Unable to find transfer with path '%s'", transfer.path().toUtf8().constData());
            return QVariant();
        }

        QDBusReply<QMap<QString, QVariant> > reply = interface.call("GetProperties");
        if (!reply.isValid()) {
            qWarning("%s returned error '%s': %s", "GetProperties", reply.error().name().toUtf8().data(), reply.error().message().toUtf8().data());
            return QVariant();
        }

        properties[transfer] = reply.value();
        values = properties[transfer];
    }
    return values[name];
}

BluetoothObexAgent::BluetoothObexAgent(BluetoothObexAgent::Type type, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothObexAgentPrivate(type, this))
{
    QDBusConnection::sessionBus().registerObject(path(), this);
}

BluetoothObexAgentPrivate::BluetoothObexAgentPrivate(BluetoothObexAgent::Type type, BluetoothObexAgent *parent)
    : QDBusAbstractAdaptor(parent),
      type(type),
      q_ptr(parent),
      obexManager(0),
      canceled(false)
{
    QString id = QUuid::createUuid().toString();
    id = id.remove('{').remove('}').remove('-');
    path = "/com/nokia/obex_agent/" + id;

    if (type == BluetoothObexAgent::Server) {
        QDBusConnection bus = QDBusConnection::sessionBus();
        if (!bus.connect("", "/", "org.openobex.Manager", "TransferStarted", "o", this, SLOT(transferStarted(QDBusObjectPath)))) {
            qWarning("BluetoothObexAgent: unable to connect org.openobex.Manager.TransferStarted signal!");
        }
        if (!bus.connect("", "/", "org.openobex.Manager", "TransferCompleted", "ob", this, SLOT(transferCompleted(QDBusObjectPath, bool)))) {
            qWarning("BluetoothObexAgent: unable to connect org.openobex.Manager.TransferCompleted signal!");
        }
    }
}

void BluetoothObexAgentPrivate::transferProgress(int total, int transfered)
{
    Q_Q(BluetoothObexAgent);

    if (q->calledFromDBus()) {
        QString transfer = q->message().path();
        emit q->progress(transfer, transfered, total);
    } else {
        qWarning("BluetoothObexAgentPrivate::transferProgress() was called outside DBus!");
    }
}

void BluetoothObexAgentPrivate::transferStarted(const QDBusObjectPath &transfer)
{
    if (transfers.contains(transfer.path())) {
        QDBusConnection bus = QDBusConnection::sessionBus();
        if (!bus.connect("", transfer.path(), "org.openobex.Transfer", "Progress", "ii", this, SLOT(transferProgress(int, int)))) {
            qWarning("BluetoothObexAgent: unable to connect org.openobex.Transfer.Progress signal!");
        }
    }
}

// Appends "_1", "_2", ... to the base name until no such file exists.
QString BluetoothObexAgentPrivate::uniqueFileName(const QString &name, const QString &mimeType)
{
    QString uniqueName = name;
    QString path = BluetoothTransferTracker::filePath(name, mimeType);
    QFileInfo info(path);
    QString directory = info.absolutePath();
    QString baseName = info.baseName();
    QString suffix = info.completeSuffix();
    int i = 1;
    while (info.exists()) {
        uniqueName = baseName % QString("_%1.").arg(i) % suffix;
        path = BluetoothTransferTracker::filePath(directory % "/" % uniqueName, mimeType);
        ++i;
        info = QFileInfo(path);
    }
    return uniqueName;
}

void BluetoothObexAgentPrivate::Cancel()
{
    Q_Q(BluetoothObexAgent);

    emit q->cancel();
}

BluetoothObexAgent::~BluetoothObexAgent()
{
}

QString BluetoothObexAgent::mimeType() const
{
    Q_D(const BluetoothObexAgent);

    return d->mimeType;
}

QString BluetoothObexAgent::fileName() const
{
    Q_D(const BluetoothObexAgent);

    return d->fileName;
}

QString BluetoothObexAgent::remoteDeviceAddress() const
{
    Q_D(const BluetoothObexAgent);

    return d->remoteDeviceAddress;
}

QString BluetoothObexAgent::path() const
{
    Q_D(const BluetoothObexAgent);

    return d->path;
}

void BluetoothObexAgentPrivate::Release()
{
}

}
