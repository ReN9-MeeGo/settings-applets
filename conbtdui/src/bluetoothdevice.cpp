// objdiff-rename: T.@0 T.clone0
// objdiff-rename: T.@1 T.clone1
#include "bluetoothdevice.h"
#include "bluetoothdevice_p.h"
#include <MLocale>
#include <QtDBus>

namespace ConnUi {

QHash<QString, int> BluetoothDevicePrivate::rssiTable;
int BluetoothDevicePrivate::deviceCount = 0;

QString BluetoothDevice::name() const
{
    d_ptr->getProperties();
    QString name;
    if (d_ptr->properties.contains("Alias")) {
        name = d_ptr->properties["Alias"].toString();
    } else {
        name = d_ptr->properties["Name"].toString();
    }
    // BlueZ uses the address with dashes as alias of a device without a name
    if (name.trimmed().isEmpty() || name.compare(address().replace(QChar(':'), "-"), Qt::CaseInsensitive) == 0) {
        return qtTrId("qtn_conn_bt_unnamed_device");
    }
    return name;
}

BluetoothDevice::BluetoothDevice(const QVariantMap &properties, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothDevicePrivate(properties))
{
    d_ptr->addParent(this);
    if (d_ptr->properties.contains("RSSI")) {
        BluetoothDevicePrivate::setRssi(address(), d_ptr->properties["RSSI"].toInt());
    }
}

int BluetoothDevice::rssi() const
{
    return BluetoothDevicePrivate::rssi(address());
}

QString BluetoothDevice::address() const
{
    d_ptr->getProperties();
    return d_ptr->resolveAddress().toUpper();
}

bool BluetoothDevice::isPaired() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Paired")) {
        return d_ptr->properties["Paired"].toBool();
    }
    return false;
}

bool BluetoothDevice::isTrusted() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Trusted")) {
        return d_ptr->properties["Trusted"].toBool();
    }
    return false;
}

bool BluetoothDevice::isConnected() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Connected")) {
        return d_ptr->properties["Connected"].toBool();
    }
    return false;
}

bool BluetoothDevice::isLegacyPairing() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Broadcaster")) {
        return false;
    }
    if (!d_ptr->properties.contains("LegacyPairing")) {
        return true;
    }
    return d_ptr->properties["LegacyPairing"].toBool();
}

BluetoothDevice::MajorClass BluetoothDevice::majorClass() const
{
    d_ptr->getProperties();
    uint majorClass = (d_ptr->properties["Class"].toULongLong() >> 8) & 0x1f;
    if (majorClass > Uncategorized) {
        majorClass = Uncategorized;
    }
    return static_cast<MajorClass>(majorClass);
}

uint BluetoothDevice::classOfDevice() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Class")) {
        return d_ptr->properties["Class"].toULongLong();
    }
    return 0;
}

BluetoothDevice::ServiceClass BluetoothDevice::serviceClass() const
{
    d_ptr->getProperties();
    return static_cast<ServiceClass>((d_ptr->properties["Class"].toULongLong() >> 16) & 0xff);
}

QStringList BluetoothDevice::uuids() const
{
    d_ptr->getProperties();
    return d_ptr->properties["UUIDs"].toStringList();
}

bool BluetoothDevice::isBlocked() const
{
    d_ptr->getProperties();
    if (d_ptr->properties.contains("Blocked")) {
        return d_ptr->properties["Blocked"].toBool();
    }
    return false;
}

void BluetoothDevicePrivate::getProperties()
{
    if (propertiesValid) {
        return;
    }
    QDBusReply<QVariantMap> reply = interface->call("GetProperties");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "GetProperties", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        properties = reply.value();
        propertiesValid = true;
        if (properties.contains("Address") && properties.contains("RSSI")) {
            setRssi(properties["Address"].toString(), properties["RSSI"].toInt());
        }
    }
}

void BluetoothDevicePrivate::setRssi(const QString &address, int value)
{
    if (value != 0) {
        if (!rssiTable.contains(address)) {
            rssiTable.insert(address, value);
        } else if (qAbs(rssiTable.value(address) - value) > 10) {
            rssiTable.insert(address, value);
        }
    }
}

void BluetoothDevicePrivate::propertyChanged(const QString &name, const QDBusVariant &value)
{
    properties[name] = value.variant();
    QString property = name.toLower();
    if (name == "Alias") {
        property = "name";
    }
    foreach (BluetoothDevice *parent, parents) {
        if (parent->metaObject()->indexOfProperty(property.toUtf8()) >= 0) {
            emit parent->propertyChanged(property);
        }
    }
}

bool BluetoothDevice::operator==(const BluetoothDevice &other) const
{
    if (!d_ptr) {
        return !other.d_ptr;
    }
    if (!other.d_ptr) {
        return false;
    }
    if (d_ptr == other.d_ptr) {
        return true;
    }
    QString address = d_ptr->resolveAddress();
    QString otherAddress = other.d_ptr->resolveAddress();
    if (!address.isEmpty() && !otherAddress.isEmpty() && address == otherAddress) {
        return true;
    } else if (d_ptr->interface && other.d_ptr->interface) {
        if (d_ptr->interface->path() == other.d_ptr->interface->path()) {
            return true;
        }
    }
    return false;
}

QString BluetoothDevicePrivate::resolveAddress() const
{
    if (propertiesValid) {
        return properties["Address"].toString();
    }
    if (!interface) {
        return QString();
    }
    // /org/bluez/<pid>/hci0/dev_XX_XX_XX_XX_XX_XX
    QString path = interface->path();
    if (path.isEmpty() || path.length() < 17) {
        return QString();
    }
    return path.right(17).replace(QChar('_'), QChar(':'));
}

BluetoothDevice &BluetoothDevice::operator=(const BluetoothDevice &other)
{
    d_ptr->removeParent(this);
    d_ptr = other.d_ptr;
    d_ptr->addParent(this);
    return *this;
}

BluetoothDevice::~BluetoothDevice()
{
    d_ptr->removeParent(this);
}

void BluetoothDevicePrivate::removeParent(BluetoothDevice *parent)
{
    parents.remove(parent);
    if (parents.count() <= 0) {
        deleteLater();
    }
}

void BluetoothDevice::setName(QString name)
{
    d_ptr->setProperty("Alias", name);
}

void BluetoothDevice::setTrusted(bool trusted)
{
    d_ptr->setProperty("Trusted", trusted);
}

void BluetoothDevice::setBlocked(bool blocked)
{
    d_ptr->setProperty("Blocked", blocked);
}

BluetoothDevicePrivate::~BluetoothDevicePrivate()
{
    if (interface) {
        interface->connection().disconnect(interface->service(), interface->path(), interface->interface(),
                                           "PropertyChanged", this, SLOT(propertyChanged(QString, QDBusVariant)));
        delete interface;
    }
    deviceCount--;
    if (deviceCount <= 0) {
        rssiTable.clear();
    }
}

void BluetoothDevicePrivate::setProperty(const QString &name, const QVariant &value)
{
    if (interface) {
        QDBusReply<void> reply = interface->call("SetProperty", name, qVariantFromValue(QDBusVariant(value)));
        if (!reply.isValid()) {
            qWarning("%s returned error '%s': %s", "SetProperty", reply.error().name().toUtf8().data(),
                     reply.error().message().toUtf8().data());
        } else {
            propertiesValid = false;
        }
    }
}

BluetoothDevice::BluetoothDevice(const QDBusObjectPath &path, QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothDevicePrivate(path))
{
    d_ptr->addParent(this);
}

void BluetoothDevice::disconnect()
{
    d_ptr->interface->asyncCall("Disconnect");
}

BluetoothDevicePrivate::BluetoothDevicePrivate(const QDBusObjectPath &path)
    : propertiesValid(false),
      interface(new QDBusInterface("org.bluez", path.path(), "org.bluez.Device", QDBusConnection::systemBus()))
{
    deviceCount++;
    if (!interface->isValid()) {
        qWarning("Unable to get device: %s", path.path().toUtf8().data());
        return;
    }
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "PropertyChanged", this, SLOT(propertyChanged(QString, QDBusVariant)));
}

BluetoothDevicePrivate::BluetoothDevicePrivate(const QVariantMap &properties)
    : propertiesValid(true),
      properties(properties),
      interface(0)
{
    deviceCount++;
}

BluetoothDevice::BluetoothDevice()
    : d_ptr(new BluetoothDevicePrivate)
{
    d_ptr->addParent(this);
}

BluetoothDevice::BluetoothDevice(const BluetoothDevice &other)
    : QObject(),
      d_ptr(other.d_ptr)
{
    d_ptr->addParent(this);
}

void BluetoothDevicePrivate::addParent(BluetoothDevice *parent)
{
    parents.insert(parent);
}

QString BluetoothDevice::path() const
{
    if (d_ptr->interface) {
        return d_ptr->interface->path();
    }
    return "";
}

int BluetoothDevicePrivate::rssi(const QString &address)
{
    if (rssiTable.contains(address)) {
        return rssiTable.value(address);
    }
    return 0;
}

// deviceCount is not changed here, but the destructor counts down
BluetoothDevicePrivate::BluetoothDevicePrivate()
    : propertiesValid(false),
      interface(0)
{
}

bool BluetoothDevice::isValid() const
{
    return d_ptr->interface && d_ptr->interface->isValid();
}

}
