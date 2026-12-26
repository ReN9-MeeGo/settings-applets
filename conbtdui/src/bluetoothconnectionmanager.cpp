#include "bluetoothconnectionmanager.h"
#include "bluetoothadapter.h"
#include "bluetoothconnectionmanager_p.h"
#include "bluetoothdeviceinfoutils.h"
#include <QtDBus>
#include <QTimer>

namespace ConnUi {

QSet<QString> BluetoothConnectionManagerPrivate::audioProfiles =
    (QStringList() << "qtn_conn_bt_a2dp" << "qtn_conn_bt_hsp" << "qtn_conn_bt_hfp").toSet();

void BluetoothConnectionManagerPrivate::devicePropertyChanged(const QString &property)
{
    if (property == "connected" && !device.isConnected()) {
        emit manager->disconnected();
    }
}

void BluetoothConnectionManager::connect()
{
    if (d_ptr->connecting) {
        return;
    }
    QStringList profiles = BluetoothDeviceInfoUtils::uuidsToProfileNames(d_ptr->device.uuids());
    foreach (QString profile, profiles) {
        if (BluetoothConnectionManagerPrivate::audioProfiles.contains(profile)) {
            d_ptr->disconnectPreviousAndConnectAudio();
            break;
        }
    }
}

void BluetoothConnectionManagerPrivate::disconnectPreviousAndConnectAudio()
{
    if (!disconnectAnyAudio()) {
        connectAudio();
    }
}

void BluetoothConnectionManagerPrivate::connectAudio()
{
    connecting = true;
    QDBusPendingCall call = createAudioInterface()->asyncCall("Connect");
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, this);
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher*)),
            this, SLOT(connectAudioCallback(QDBusPendingCallWatcher*)));
}

bool BluetoothConnectionManagerPrivate::disconnectAnyAudio()
{
    BluetoothAdapter *adapter = BluetoothAdapter::defaultAdapter();
    QList<BluetoothDevice> devices = adapter->listDevices();
    foreach (BluetoothDevice device, devices) {
        BluetoothConnectionManager *other = new BluetoothConnectionManager(device, 0);
        if (other->isAudioConnected()) {
            connect(other, SIGNAL(disconnected()), this, SLOT(deviceDisconnected()));
            other->disconnect();
            delete adapter;
            return true;
        }
        delete other;
    }
    delete adapter;
    return false;
}

bool BluetoothConnectionManager::isAudioConnected()
{
    QDBusReply<QVariantMap> reply = d_ptr->createAudioInterface()->call("GetProperties");
    if (!reply.isValid()) {
        qWarning("Unable to get properties from org.bluez.Audio");
        return false;
    }
    QString state = reply.value()["State"].toString();
    return state == "connected";
}

QDBusInterface *BluetoothConnectionManagerPrivate::createAudioInterface()
{
    if (!audioInterface) {
        audioInterface = new QDBusInterface("org.bluez", device.path(), "org.bluez.Audio",
                                            QDBusConnection::systemBus());
    }
    return audioInterface;
}

bool BluetoothConnectionManager::isConnectable() const
{
    return isConnectable(d_ptr->device);
}

bool BluetoothConnectionManager::isConnectable(const BluetoothDevice &device)
{
    QStringList profiles = BluetoothDeviceInfoUtils::uuidsToProfileNames(device.uuids());
    foreach (QString profile, profiles) {
        if (BluetoothConnectionManagerPrivate::audioProfiles.contains(profile)) {
            return true;
        }
    }
    return false;
}

bool BluetoothConnectionManager::shouldAutoConnect() const
{
    QStringList profiles = BluetoothDeviceInfoUtils::uuidsToProfileNames(d_ptr->device.uuids());
    foreach (QString profile, profiles) {
        if (BluetoothConnectionManagerPrivate::audioProfiles.contains(profile)) {
            return true;
        }
    }
    return false;
}

void BluetoothConnectionManager::disconnect()
{
    if (!d_ptr->device.isConnected()) {
        emit disconnectionFailed("Not connected");
    }
    d_ptr->device.disconnect();
}

void BluetoothConnectionManagerPrivate::connectAudioCallback(QDBusPendingCallWatcher *watcher)
{
    connecting = false;
    QDBusPendingReply<> reply = *watcher;
    if (reply.isError()) {
        QDBusError error = reply.error();
        qWarning("connectAudioCallback failed: %s, %s", error.name().toUtf8().constData(),
                 error.message().toUtf8().constData());
        emit manager->connectionFailed(error.name());
    } else {
        emit manager->connected();
    }
    watcher->deleteLater();
}

void BluetoothConnectionManagerPrivate::disconnectFailed()
{
    sender()->deleteLater();
    emit manager->connectionFailed("Couldn't disconnect previous");
}

BluetoothConnectionManagerPrivate::~BluetoothConnectionManagerPrivate()
{
    delete audioInterface;
}

BluetoothConnectionManager::BluetoothConnectionManager(const BluetoothDevice &device, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothConnectionManagerPrivate(device, this))
{
}

BluetoothConnectionManagerPrivate::BluetoothConnectionManagerPrivate(const BluetoothDevice &device,
                                                                     BluetoothConnectionManager *manager)
    : QObject(manager),
      device(device),
      audioInterface(0),
      connecting(false),
      manager(manager)
{
    connect(&this->device, SIGNAL(propertyChanged(QString)), this, SLOT(devicePropertyChanged(QString)));
}

void BluetoothConnectionManagerPrivate::deviceDisconnected()
{
    sender()->deleteLater();
    QTimer::singleShot(1000, this, SLOT(connectAudio()));
}

BluetoothConnectionManager::~BluetoothConnectionManager()
{
}

const BluetoothDevice &BluetoothConnectionManager::device() const
{
    return d_ptr->device;
}

}
