#include "nfcbluetoothhandoverinfo.h"
#include "nfcbluetoothhandoverinfo_p.h"
#include "bluetoothadapter.h"
#include "bluetoothdevice.h"
#include <QDBusArgument>
#include <QDBusMetaType>

using namespace ConnUi;

Q_DECLARE_METATYPE(ConnUi::BluetoothHandoverData)

namespace ConnUi {

NfcBluetoothHandoverInfo::NfcBluetoothHandoverInfo(const QVariant &data)
    : d_ptr(new NfcBluetoothHandoverInfoPrivate(data))
{
}

NfcBluetoothHandoverInfoPrivate::NfcBluetoothHandoverInfoPrivate(const QVariant &data)
    : creating(false),
      data(data),
      device(0),
      adapter(0)
{
    qDBusRegisterMetaType<BluetoothHandoverData>();
    qvariant_cast<QDBusArgument>(data) >> handover;
}

NfcBluetoothHandoverInfoPrivate::~NfcBluetoothHandoverInfoPrivate()
{
    delete device;
    delete adapter;
}

BluetoothDevice NfcBluetoothHandoverInfo::device() const
{
    NfcBluetoothHandoverInfoPrivate *d = d_ptr;
    if (!d->device) {
        switch (d->creating) {
        case true: break;
        default: d->startCreatingDevice();
        }
    }
    if (d->creating) {
        d->eventLoop.exec();
    }
    if (!d->device) {
        return BluetoothDevice();
    }
    return *d->device;
}

bool NfcBluetoothHandoverInfoPrivate::startCreatingDevice()
{
    if (creating) {
        return true;
    }
    if (device) {
        if (device->isValid()) {
            return true;
        }
        delete device;
        device = 0;
    }
    if (!adapter) {
        adapter = BluetoothAdapter::defaultAdapter();
        if (!adapter || !adapter->isValid()) {
            qWarning("NfcBluetoothHandoverInfo: No Bluetooth adapter for creating device");
            return false;
        }
    }
    connect(adapter, SIGNAL(deviceCreated(BluetoothDevice)), this, SLOT(deviceCreated(BluetoothDevice)));
    connect(adapter, SIGNAL(deviceCreationFailed(QString)), this, SLOT(deviceCreationFailed(QString)));
    QVariantMap properties;
    properties["Address"] = handover.address;
    adapter->startCreatingDevice(BluetoothDevice(properties));
    creating = true;
    return true;
}

}

QDBusArgument &operator<<(QDBusArgument &argument, const BluetoothHandoverData &data)
{
    argument.beginStructure();
    argument << QDBusObjectPath(data.path) << data.address;
    argument.endStructure();
    return argument;
}

const QDBusArgument &operator>>(const QDBusArgument &argument, BluetoothHandoverData &data)
{
    argument.beginStructure();
    argument >> data.path;
    argument >> data.address;
    argument.endStructure();
    return argument;
}

namespace ConnUi {

void NfcBluetoothHandoverInfoPrivate::deviceCreated(const BluetoothDevice &newDevice)
{
    if (newDevice.address() != handover.address) {
        qWarning("NfcBluetoothHandoverInfo: device %s created when expecting creation of %s",
                 newDevice.address().toUtf8().constData(), handover.address.toUtf8().constData());
        return;
    }
    device = new BluetoothDevice(newDevice);
    disconnect(adapter, 0, this, 0);
    creating = false;
    eventLoop.exit();
}

void NfcBluetoothHandoverInfoPrivate::deviceCreationFailed(const QString &reason)
{
    qWarning("NfcBluetoothHandoverInfo: Unable to create device %s: %s", handover.address.toUtf8().constData(),
             reason.toUtf8().constData());
    disconnect(adapter, 0, this, 0);
    creating = false;
    eventLoop.exit();
}

QString NfcBluetoothHandoverInfo::deviceAddress() const
{
    return d_ptr->handover.address;
}

NfcBluetoothHandoverInfo::~NfcBluetoothHandoverInfo()
{
    delete d_ptr;
}

}
