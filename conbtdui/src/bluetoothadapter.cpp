// objdiff-rename: T.* T.clone2
#include "bluetoothadapter.h"
#include "bluetoothadapter_p.h"
#include "bluetoothagent.h"
#include <MGConfItem>
#include <QtDBus>
#include <QTimer>
#include <radiostate.h>

namespace ConnUi {

BluetoothAdapterPrivate *BluetoothAdapterPrivate::globalInstance = 0;
int BluetoothAdapterPrivate::refCount = 0;

BluetoothAdapter *BluetoothAdapter::defaultAdapter()
{
    return new BluetoothAdapter;
}

void BluetoothAdapterPrivate::disconnectAndPowerOff()
{
    disconnectAll();
    if (devices.isEmpty()) {
        powerOff();
    }
}

void BluetoothAdapterPrivate::sessionRequestReply(QDBusPendingCallWatcher *watcher)
{
    QDBusPendingReply<> reply = *watcher;
    if (!reply.isError()) {
        foreach (BluetoothAdapter *adapter, adapters) {
            emit adapter->sessionObtained();
        }
    } else {
        QDBusError error = reply.error();
        qWarning("Session request failed: %s, %s", error.name().toUtf8().constData(),
                 error.message().toUtf8().constData());
        foreach (BluetoothAdapter *adapter, adapters) {
            emit adapter->sessionRejected();
        }
    }
    watcher->deleteLater();
}

void BluetoothAdapterPrivate::propertyChanged(const QString &property, const QDBusVariant &value)
{
    if (property == "Discoverable" && poweredOn) {
        // the adapter was just switched on: go back to the saved visibility
        if (savedDiscoverableStatus() != value.variant().toBool() && discoverableSync) {
            setProperty("Discoverable", savedDiscoverableStatus());
        } else if (savedDiscoverableStatus() == value.variant().toBool()) {
            properties[property] = value.variant();
        }
        poweredOn = false;
        return;
    }
    properties[property] = value.variant();
    QString name = property.toLower();
    if (BluetoothAdapter::staticMetaObject.indexOfProperty(name.toUtf8()) >= 0) {
        foreach (BluetoothAdapter *adapter, adapters) {
            emit adapter->propertyChanged(name);
        }
    }
    if (property == "Powered" && properties["Powered"].toBool()) {
        poweredOn = true;
    }
}

QString BluetoothAdapter::address() const
{
    d_ptr->getProperties();
    return d_ptr->properties["Address"].toString();
}

BluetoothAdapter::BluetoothAdapter(QObject *parent)
    : QObject(parent),
      d_ptr(BluetoothAdapterPrivate::globalInstance)
{
    if (!d_ptr) {
        BluetoothAdapterPrivate::refCount = 1;
        BluetoothAdapterPrivate::globalInstance = new BluetoothAdapterPrivate;
        d_ptr = BluetoothAdapterPrivate::globalInstance;
    } else {
        BluetoothAdapterPrivate::refCount++;
    }
    d_ptr->adapters.append(this);
}

void BluetoothAdapter::setName(const QString &name)
{
    d_ptr->setProperty("Name", name);
}

void BluetoothAdapter::releaseSession()
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("ReleaseSession");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "ReleaseSession", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

bool BluetoothAdapter::isPowered() const
{
    d_ptr->getProperties();
    return d_ptr->properties["Powered"].toBool();
}

void BluetoothAdapter::stopDiscovery()
{
    if (!isValid()) {
        return;
    }
    if (!d_ptr->interface->connection().disconnect(d_ptr->interface->service(), d_ptr->interface->path(),
            d_ptr->interface->interface(), "DeviceFound", d_ptr, SLOT(deviceFound(QString, QVariantMap)))) {
        qWarning("stopDiscovery: Disconnection failed");
    }
    QDBusReply<void> reply = d_ptr->interface->call("StopDiscovery");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "StopDiscovery", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

BluetoothDevice BluetoothAdapterPrivate::deviceForAddress(const QString &address) const
{
    if (!isValid()) {
        return BluetoothDevice();
    }
    QDBusReply<QDBusObjectPath> reply = interface->call("FindDevice", address);
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "FindDevice", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
        QVariantMap properties;
        properties["Address"] = address;
        return BluetoothDevice(properties);
    }
    return BluetoothDevice(reply.value());
}

void BluetoothAdapterPrivate::deviceFound(const QString &address, const QVariantMap &value)
{
    QVariantMap properties(value);
    properties["Address"] = address;
    BluetoothDevice device(properties);
    foreach (BluetoothAdapter *adapter, adapters) {
        emit adapter->deviceDiscovered(device);
    }
}

BluetoothAdapterPrivate::BluetoothAdapterPrivate()
    : unused(false),
      propertiesValid(false),
      interface(0),
      radioState(0),
      serviceWatcher(new QDBusServiceWatcher("org.bluez", QDBusConnection::systemBus())),
      serviceAvailable(false),
      timer(new QTimer(this)),
      retryCount(0),
      poweredOn(false),
      discoverableSync(false)
{
    connect(serviceWatcher, SIGNAL(serviceRegistered(QString)), this, SLOT(serviceRegistered()));
    connect(serviceWatcher, SIGNAL(serviceUnregistered(QString)), this, SLOT(serviceUnregistered()));
    connect(timer, SIGNAL(timeout()), this, SLOT(getBluezAdapter()));
    connect(this, SIGNAL(discoverableStateInconsistent()), this, SLOT(restoreVisibility()));
    getBluezAdapter();
    radioState = new RadioState(RadioState::Bluetooth, this);
}

void BluetoothAdapter::setPowered(bool powered)
{
    if (!powered) {
        d_ptr->disconnectAndPowerOff();
    } else {
        d_ptr->radioState->setEnabled(true);
    }
}

void BluetoothAdapter::startCreatingPairedDevice(const BluetoothDevice &device, const BluetoothAgent *agent)
{
    if (!isValid()) {
        return;
    }
    QDBusMessage message = QDBusMessage::createMethodCall(d_ptr->interface->service(), d_ptr->interface->path(),
                                                          d_ptr->interface->interface(), "CreatePairedDevice");
    message.setArguments(QList<QVariant>() << device.address()
                         << qVariantFromValue(QDBusObjectPath(agent ? agent->path() : ""))
                         << "");
    QDBusPendingCall call = d_ptr->interface->connection().asyncCall(message, 120000);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, this);
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher*)),
            d_ptr, SLOT(deviceCreationFinished(QDBusPendingCallWatcher*)));
}

void BluetoothAdapter::cancelDeviceCreation(const BluetoothDevice &device)
{
    if (!isValid()) {
        return;
    }
    d_ptr->interface->asyncCall("CancelDeviceCreation", qVariantFromValue(device.address()));
}

void BluetoothAdapter::setDiscoverable(bool discoverable)
{
    if (isPowered()) {
        d_ptr->setProperty("Discoverable", discoverable);
    }
    d_ptr->setSavedDiscoverableStatus(discoverable);
}

void BluetoothAdapterPrivate::deviceCreationFinished(QDBusPendingCallWatcher *watcher)
{
    QDBusObjectPath path;
    QDBusPendingReply<QDBusObjectPath> reply = *watcher;
    if (!reply.isError()) {
        path = reply.value();
    } else {
        QDBusError error = reply.error();
        if (error.name() == "org.bluez.Error.AlreadyExists") {
            QString address = watcher->property("BT address").toString();
            path = QDBusObjectPath(deviceForAddress(address).path());
        }
        if (path.path().isEmpty()) {
            qWarning("Device creation failed: %s, %s", error.name().toUtf8().constData(),
                     error.message().toUtf8().constData());
            foreach (BluetoothAdapter *adapter, adapters) {
                emit adapter->deviceCreationFailed(error.name());
            }
            watcher->deleteLater();
            return;
        }
    }
    deviceCreated(path);
    watcher->deleteLater();
}

BluetoothAdapterPrivate::~BluetoothAdapterPrivate()
{
    foreach (BluetoothDevice *device, devices) {
        delete device;
    }
    delete interface;
    delete serviceWatcher;
}

BluetoothDevice BluetoothAdapter::deviceForAddress(const QString &address) const
{
    return d_ptr->deviceForAddress(address);
}

void BluetoothAdapterPrivate::deviceDisconnected(const QString &property)
{
    if ("connected" == property) {
        BluetoothDevice *device = qobject_cast<BluetoothDevice *>(sender());
        if (device && !device->isConnected()) {
            disconnect(device, SIGNAL(propertyChanged(QString)), this, SLOT(deviceDisconnected(QString)));
            devices.removeAll(device);
            device->deleteLater();
            if (devices.isEmpty()) {
                powerOff();
            }
        }
    }
}

bool BluetoothAdapter::isDiscovering() const
{
    d_ptr->getProperties();
    return d_ptr->properties["Discovering"].toBool();
}

bool BluetoothAdapterPrivate::savedDiscoverableStatus() const
{
    MGConfItem item("/system/osso/connectivity/BT/visible");
    if (item.value().isValid()) {
        return item.value().toBool();
    }
    return properties.value("Discoverable").toBool();
}

void BluetoothAdapterPrivate::restoreVisibility()
{
    bool discoverable = savedDiscoverableStatus();
    setProperty("Discoverable", discoverable);
}

void BluetoothAdapter::startCreatingDevice(const BluetoothDevice &device)
{
    if (!isValid()) {
        return;
    }
    QDBusMessage message = QDBusMessage::createMethodCall(d_ptr->interface->service(), d_ptr->interface->path(),
                                                          d_ptr->interface->interface(), "CreateDevice");
    message.setArguments(QList<QVariant>() << device.address());
    QDBusPendingCall call = d_ptr->interface->connection().asyncCall(message, 120000);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, this);
    watcher->setProperty("BT address", device.address());
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher*)),
            d_ptr, SLOT(deviceCreationFinished(QDBusPendingCallWatcher*)));
}

bool BluetoothAdapter::isDiscoverable() const
{
    if (isPowered()) {
        d_ptr->getProperties();
        return d_ptr->properties["Discoverable"].toBool();
    }
    return d_ptr->savedDiscoverableStatus();
}

void BluetoothAdapterPrivate::powerOff()
{
    radioState->setEnabled(false);
    propertyChanged("Powered", QDBusVariant(false));
}

void BluetoothAdapter::registerAgent(const BluetoothAgent &agent)
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("RegisterAgent", qVariantFromValue(QDBusObjectPath(agent.path())), "");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "RegisterAgent", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void BluetoothAdapterPrivate::serviceUnregistered()
{
    serviceAvailable = false;
    delete interface;
    interface = 0;
    foreach (BluetoothAdapter *adapter, adapters) {
        emit adapter->adapterInvalid();
    }
}

void BluetoothAdapterPrivate::getBluezAdapter()
{
    if (timer->isActive()) {
        retryCount++;
        if (retryCount > 3) {
            timer->stop();
        } else {
            timer->setInterval(timer->interval() * 2);
        }
    }
    if (interface) {
        delete interface;
        interface = 0;
    }
    QDBusInterface manager("org.bluez", "/", "org.bluez.Manager", QDBusConnection::systemBus());
    if (!manager.isValid()) {
        qWarning("Bluez does not exist");
        return;
    }
    QDBusReply<QDBusObjectPath> reply = manager.call("DefaultAdapter");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "DefaultAdapter", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
        return;
    }
    interface = new QDBusInterface("org.bluez", reply.value().path(), "org.bluez.Adapter",
                                   QDBusConnection::systemBus());
    if (!interface->isValid()) {
        qWarning("Unable to get adapter proxy for %s", reply.value().path().toUtf8().constData());
        return;
    }
    connect(interface, SIGNAL(PropertyChanged(QString, QDBusVariant)),
            this, SLOT(propertyChanged(QString, QDBusVariant)));
    connect(interface, SIGNAL(DeviceCreated(QDBusObjectPath)), this, SLOT(deviceCreated(QDBusObjectPath)));
    connect(interface, SIGNAL(DeviceRemoved(QDBusObjectPath)), this, SLOT(deviceRemoved(QDBusObjectPath)));
    timer->stop();
    serviceAvailable = true;
    foreach (BluetoothAdapter *adapter, adapters) {
        emit adapter->adapterValid();
    }
}

void BluetoothAdapterPrivate::setProperty(const QString &name, const QVariant &value)
{
    if (!isValid()) {
        return;
    }
    if (name == "discoverableSync") {
        discoverableSync = value.toBool();
        return;
    }
    QDBusReply<void> reply = interface->call("SetProperty", name, qVariantFromValue(QDBusVariant(value)));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "SetProperty", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        propertiesValid = false;
    }
}

bool BluetoothAdapter::isValid() const
{
    return d_ptr->isValid();
}

bool BluetoothAdapter::isDiscoverableSync() const
{
    return d_ptr->discoverableSync;
}

QString BluetoothAdapter::name() const
{
    d_ptr->getProperties();
    return d_ptr->properties["Name"].toString();
}

void BluetoothAdapterPrivate::serviceRegistered()
{
    serviceAvailable = true;
    retryCount = 0;
    timer->start(1000);
}

void BluetoothAdapterPrivate::disconnectAll()
{
    devices.clear();
    QList<BluetoothDevice> known = listDevices();
    foreach (BluetoothDevice device, known) {
        if (device.isConnected()) {
            BluetoothDevice *connected = new BluetoothDevice(device);
            devices.append(connected);
            connect(connected, SIGNAL(propertyChanged(QString)), this, SLOT(deviceDisconnected(QString)));
            connected->disconnect();
        }
    }
}

uint BluetoothAdapter::classOfDevice() const
{
    d_ptr->getProperties();
    return d_ptr->properties["Class"].toULongLong();
}

void BluetoothAdapter::restoreVisibility()
{
    d_ptr->restoreVisibility();
}

void BluetoothAdapter::unregisterAgent(const BluetoothAgent &agent)
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("UnregisterAgent", qVariantFromValue(QDBusObjectPath(agent.path())));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "UnregisterAgent", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void BluetoothAdapter::startDiscovery()
{
    if (!isValid()) {
        return;
    }
    if (!d_ptr->interface->connection().connect(d_ptr->interface->service(), d_ptr->interface->path(),
            d_ptr->interface->interface(), "DeviceFound", d_ptr, SLOT(deviceFound(QString, QVariantMap)))) {
        qWarning("startDiscovery: Connection failed");
    }
    QDBusReply<void> reply = d_ptr->interface->call("StartDiscovery");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "StartDiscovery", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void BluetoothAdapter::setDiscoverableSync(bool sync)
{
    d_ptr->discoverableSync = sync;
}

bool BluetoothAdapterPrivate::isValid() const
{
    return interface && interface->isValid();
}

void BluetoothAdapter::requestSession()
{
    if (!isValid()) {
        return;
    }
    QDBusMessage message = QDBusMessage::createMethodCall(d_ptr->interface->service(), d_ptr->interface->path(),
                                                          d_ptr->interface->interface(), "RequestSession");
    QDBusPendingCall call = d_ptr->interface->connection().asyncCall(message, 120000);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, this);
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher*)),
            d_ptr, SLOT(sessionRequestReply(QDBusPendingCallWatcher*)));
}

void BluetoothAdapterPrivate::setSavedDiscoverableStatus(bool discoverable)
{
    MGConfItem item("/system/osso/connectivity/BT/visible");
    item.set(discoverable);
}

void BluetoothAdapter::removeDevice(const BluetoothDevice &device)
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("RemoveDevice", qVariantFromValue(QDBusObjectPath(device.path())));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "RemoveDevice", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void BluetoothAdapterPrivate::deviceCreated(const QDBusObjectPath &path)
{
    BluetoothDevice device(path);
    foreach (BluetoothAdapter *adapter, adapters) {
        emit adapter->deviceCreated(device);
    }
}

void BluetoothAdapterPrivate::deviceRemoved(const QDBusObjectPath &path)
{
    BluetoothDevice device(path);
    foreach (BluetoothAdapter *adapter, adapters) {
        emit adapter->deviceRemoved(device);
    }
}

QList<BluetoothDevice> BluetoothAdapter::listDevices() const
{
    return d_ptr->listDevices();
}

QList<BluetoothDevice> BluetoothAdapterPrivate::listDevices() const
{
    QList<BluetoothDevice> devices;
    if (!isValid()) {
        return devices;
    }
    QDBusReply<QList<QDBusObjectPath> > reply = interface->call("ListDevices");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "ListDevices", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        QDBusObjectPath path;
        foreach (path, reply.value()) {
            devices.append(BluetoothDevice(path));
        }
    }
    return devices;
}

void BluetoothAdapterPrivate::getProperties()
{
    if (propertiesValid || !isValid()) {
        return;
    }
    QDBusReply<QVariantMap> reply = interface->call("GetProperties");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "GetProperties", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        properties = reply.value();
        propertiesValid = true;
    }
}

BluetoothAdapter::~BluetoothAdapter()
{
    d_ptr->adapters.removeAll(this);
    if (--BluetoothAdapterPrivate::refCount <= 0) {
        if (BluetoothAdapterPrivate::globalInstance) {
            delete BluetoothAdapterPrivate::globalInstance;
            BluetoothAdapterPrivate::globalInstance = 0;
        }
        BluetoothAdapterPrivate::refCount = 0;
    }
    d_ptr = 0;
}

}
