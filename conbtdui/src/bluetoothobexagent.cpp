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
    QDBusServiceWatcher *watcher = new QDBusServiceWatcher("org.openobex", QDBusConnection::sessionBus());
    watcher->setParent(this);
    connect(watcher, SIGNAL(serviceRegistered(QString)), d_ptr, SLOT(obexServiceRegistered(QString)));
    connect(watcher, SIGNAL(serviceUnregistered(QString)), d_ptr, SLOT(obexServiceUnregistered(QString)));

    QDBusConnectionInterface *interface = QDBusConnection::sessionBus().interface();
    if (!interface->isServiceRegistered("org.openobex")) {
        d_ptr->obexServiceUnregistered("org.openobex");
    } else {
        d_ptr->obexServiceRegistered("org.openobex");
    }
}

BluetoothObexAgentPrivate::~BluetoothObexAgentPrivate()
{
    if (obexManager) {
        QDBusObjectPath agentPath(agent->path());
        QDBusReply<void> reply = obexManager->call("UnregisterAgent", qVariantFromValue(agentPath));
        if (!reply.isValid()) {
            qWarning() << "BluetoothObexAgentPrivate: DBus error when unregistering obexd agent:" << reply.error();
        }
    }
}

// NONMATCHING: block order (bisim equal)
void BluetoothObexAgentPrivate::obexServiceRegistered(const QString &service)
{
    if (service == "org.openobex") {
        delete obexManager;
        obexManager =
            new QDBusInterface("org.openobex", "/", "org.openobex.Manager", QDBusConnection::sessionBus());
        if (!obexManager->isValid()) {
            qWarning("BluetoothObexAgentPrivate: obexManager is not valid!");
            return;
        }
        QDBusReply<void> reply =
            obexManager->call("RegisterAgent", qVariantFromValue(QDBusObjectPath(agent->path())));
        if (!reply.isValid()) {
            qWarning() << "BluetoothObexAgentPrivate: dbus error: " << reply.error();
        } else {
            emit agent->serviceRegistered();
        }
    }
}

void BluetoothObexAgentPrivate::Complete(const QDBusObjectPath &transfer)
{
    removeTransfer(transfer);
    emit agent->complete(transfer.path());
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

QString BluetoothObexAgentPrivate::Request(const QDBusObjectPath &transfer, const QDBusMessage &dbusMessage)
{
    QString name = transferProperty(transfer, "Filename").toString();
    qulonglong size = transferProperty(transfer, "Size").toULongLong();
    dbusMessage.setDelayedReply(true);
    requests.insert(transfer, dbusMessage);
    emit agent->authorizationRequested(transfer.path(), name, "", size, 0);
    return QString();
}

void BluetoothObexAgent::authorizeTransfer(const QString &transfer, const QString &fileName)
{
    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d_ptr->requests.take(transferPath);
    if (request.type() == QDBusMessage::InvalidMessage) {
        qWarning("Invalid request for transfer '%s'", transfer.toUtf8().constData());
        return;
    }
    QDBusMessage reply = request.createReply();
    reply << fileName;
    QDBusConnection::sessionBus().send(reply);
    d_ptr->properties.remove(transferPath);
    d_ptr->requests.remove(transferPath);
}

void BluetoothObexAgentPrivate::Progress(const QDBusObjectPath &transfer, qulonglong transferred)
{
    qulonglong size = transferProperty(transfer, "Size").toULongLong();
    emit agent->progress(transfer.path(), transferred, size);
}

void BluetoothObexAgentPrivate::Error(const QDBusObjectPath &transfer, const QString &message)
{
    removeTransfer(transfer);
    emit agent->error(transfer.path(), message);
}

QString BluetoothObexAgentPrivate::Authorize(const QDBusObjectPath &transfer, const QString &btAddress, const QString &name, const QString &type, int length, int time, const QDBusMessage &dbusMessage)
{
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
    emit agent->authorizationRequested(transfer.path(), fileName, fileType, length, time);
    return QString();
}

QVariant BluetoothObexAgentPrivate::transferProperty(const QDBusObjectPath &transfer, const QString &name)
{
    QMap<QString, QVariant> values = properties[transfer];
    if (values.isEmpty()) {
        QDBusInterface interface("org.openobex.client", transfer.path(), "org.openobex.Transfer");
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

void BluetoothObexAgentPrivate::transferCompleted(const QDBusObjectPath &transfer, bool success)
{
    QDBusConnection::sessionBus().disconnect("", transfer.path(), "org.openobex.Transfer", "Progress", "ii", this, SLOT(transferProgress(int, int)));
    removeTransfer(transfer);
    if (success) {
        emit agent->complete(transfer.path());
    } else if (canceled) {
        emit agent->error(transfer.path(), "Transfer canceled");
    } else {
        emit agent->error(transfer.path(), "Transfer completed unsuccessfully");
    }
}

void BluetoothObexAgentPrivate::obexServiceUnregistered(const QString &service)
{
    if (service == "org.openobex") {
        if (!currentTransfer.path().isEmpty()) {
            emit agent->error(currentTransfer.path(), "");
            removeTransfer(currentTransfer);
        }
        emit agent->serviceUnregistered();

        QDBusReply<void> reply = QDBusConnection::sessionBus().interface()->startService("org.openobex");
        if (!reply.isValid()) {
            qWarning("BluetoothObexAgentPrivate: Unable to start service %s", "org.openobex");
        }
    }
}

void BluetoothObexAgent::rejectTransfer(const QString &transfer)
{
    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d_ptr->requests.take(transferPath);
    if (request.type() == QDBusMessage::InvalidMessage) {
        qWarning("Invalid request for transfer '%s'", transfer.toUtf8().constData());
        return;
    }
    QDBusMessage reply = request.createErrorReply("org.openobex.Error.Rejected", "");
    QDBusConnection::sessionBus().send(reply);
    d_ptr->removeTransfer(transferPath);
}

void BluetoothObexAgent::cancelTransfer(const QString &transfer)
{
    QDBusObjectPath transferPath(transfer);
    QDBusMessage request = d_ptr->requests.take(transferPath);
    if (request.type() != QDBusMessage::InvalidMessage) {
        QDBusMessage reply = request.createErrorReply("org.openobex.Error.Canceled", "");
        QDBusConnection::sessionBus().send(reply);
        d_ptr->removeTransfer(transferPath);
    } else {
        d_ptr->canceled = true;
        QDBusInterface interface(d_ptr->transfers.contains(transfer) ? "org.openobex" : "org.openobex.client", transfer, "org.openobex.Transfer");
        QDBusReply<void> reply = interface.call("Cancel");
        if (!reply.isValid()) {
            qWarning("%s returned error '%s': %s", "Cancel", reply.error().name().toUtf8().data(), reply.error().message().toUtf8().data());
        }
    }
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
      agent(parent),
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
    if (!agent->calledFromDBus()) {
        qWarning("BluetoothObexAgentPrivate::transferProgress() was called outside DBus!");
        return;
    }
    QString transfer = agent->message().path();
    emit agent->progress(transfer, transfered, total);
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
    for (uint i = 1; info.exists(); ++i) {
        uniqueName = baseName % QString("_%1.").arg(i) % suffix;
        path = BluetoothTransferTracker::filePath(directory % "/" % uniqueName, mimeType);
        info = QFileInfo(path);
    }
    return uniqueName;
}

void BluetoothObexAgentPrivate::Cancel()
{
    emit agent->cancel();
}

BluetoothObexAgent::~BluetoothObexAgent()
{
}

void BluetoothObexAgentPrivate::Release()
{
}

QString BluetoothObexAgent::path() const
{
    Q_D(const BluetoothObexAgent);

    return d->path;
}

QString BluetoothObexAgent::remoteDeviceAddress() const
{
    Q_D(const BluetoothObexAgent);

    return d->remoteDeviceAddress;
}

QString BluetoothObexAgent::fileName() const
{
    Q_D(const BluetoothObexAgent);

    return d->fileName;
}

QString BluetoothObexAgent::mimeType() const
{
    Q_D(const BluetoothObexAgent);

    return d->mimeType;
}

}
