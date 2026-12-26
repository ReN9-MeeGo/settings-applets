// objdiff-rename: T.* T.clone3
#include "bluetoothdevicemodel.h"
#include "bluetoothadapter.h"
#include "bluetoothconnectionmanager.h"
#include "bluetoothdevice.h"
#include "bluetoothdevicemodel_p.h"
#include <simpleinformationbanner.h>

namespace ConnUi {

void BluetoothDeviceModelPrivate::deviceRemoved(const BluetoothDevice &device)
{
    if (pairingDevice && device.address() == pairingDevice->address()) {
        removeDevice(device);
        // keep the device in the list while it is paired again
        QVariantMap properties;
        properties.insert("Alias", pairingDevice->name());
        properties.insert("Address", pairingDevice->address());
        properties.insert("LegacyPairing", pairingDevice->isLegacyPairing());
        properties.insert("Class", pairingDevice->classOfDevice());
        BluetoothDevice kept(properties);
        updateDevice(kept, true, false);
        deletePairingDevice();
    } else {
        removeDevice(device);
    }
}

void BluetoothDeviceModelPrivate::devicePropertyChanged(const QString &property)
{
    BluetoothDevice *sent = qobject_cast<BluetoothDevice *>(sender());
    if (!sent) {
        qWarning("devicePropertyChanged: device == 0");
        return;
    }
    if ("paired" == property && pairingDevice && sent->isPaired()) {
        deletePairingDevice();
    }
    BluetoothDevice device(*sent);
    updateDevice(device, true, "connected" == property || "uuids" == property);
}

void BluetoothDeviceModelPrivate::adapterPropertyChanged(const QString &property)
{
    if ("powered" == property) {
        if (!adapter->isPowered()) {
            foreach (BluetoothDevice *device, devices) {
                if (!device->isPaired() && !device->isBlocked()) {
                    removeDevice(*device);
                }
            }
        }
    }
}

BluetoothDeviceModel::BluetoothDeviceModel(BluetoothAdapter *adapter, QObject *parent)
    : QAbstractTableModel(parent),
      d_ptr(0)
{
    d_ptr = new BluetoothDeviceModelPrivate(this, adapter);
    d_ptr->headers.append("BluetoothDevice:Cod");
    d_ptr->headers.append("BluetoothDevice:Name");
    d_ptr->headers.append("BluetoothDevice:Paired");
    d_ptr->headers.append("BluetoothDevice:Trusted");
    d_ptr->headers.append("BluetoothDevice:ConnectionStatus");
    d_ptr->headers.append("BluetoothDevice:ConnectableColumn");
    d_ptr->headers.append("BluetoothDevice:Active");
    d_ptr->headers.append("BluetoothDevice:Blocked");
    d_ptr->headers.append("BluetoothDevice:Address");
}

BluetoothDeviceModelPrivate::BluetoothDeviceModelPrivate(BluetoothDeviceModel *model, BluetoothAdapter *adapter)
    : model(model),
      adapter(adapter),
      pairingDevice(0),
      deletingPairingDevice(false)
{
    if (!adapter) {
        qWarning("Constructing BluetoothDeviceModel without adapter!");
    } else {
        loadPairedDevices();
        connect(adapter, SIGNAL(propertyChanged(QString)), this, SLOT(adapterPropertyChanged(QString)));
        connect(adapter, SIGNAL(deviceCreated(BluetoothDevice)), this, SLOT(deviceCreated(BluetoothDevice)));
        connect(adapter, SIGNAL(deviceRemoved(BluetoothDevice)), this, SLOT(deviceRemoved(BluetoothDevice)));
        connect(adapter, SIGNAL(deviceDiscovered(BluetoothDevice)),
                this, SLOT(deviceDiscovered(BluetoothDevice)));
        connect(adapter, SIGNAL(adapterInvalid()), this, SLOT(adapterDisappeared()));
        connect(adapter, SIGNAL(adapterValid()), this, SLOT(adapterAppeared()));
    }
}

void BluetoothDeviceModelPrivate::adapterAppeared()
{
    if (devices.isEmpty()) {
        loadPairedDevices();
    }
}

void BluetoothDeviceModelPrivate::loadPairedDevices()
{
    foreach (BluetoothDevice device, adapter->listDevices()) {
        deviceCreated(device);
    }
}

void BluetoothDeviceModelPrivate::deviceDiscovered(const BluetoothDevice &device)
{
    foreach (BluetoothDevice *known, devices) {
        if (*known == device) {
            bool same = !known->path().isEmpty() || !hasDeviceChanged(*known, device);
            if (same) {
                return;
            }
            break;
        }
    }
    updateDevice(device, true, false);
}

void BluetoothDeviceModelPrivate::deviceCreated(const BluetoothDevice &device)
{
    bool found = false;
    foreach (BluetoothDevice *known, devices) {
        if (*known == device) {
            found = true;
            break;
        }
    }
    if (!found) {
        BluetoothDevice *created = new BluetoothDevice(device);
        connect(created, SIGNAL(propertyChanged(QString)), this, SLOT(devicePropertyChanged(QString)));
        hiddenDevices.append(created);
    }
    updateDevice(device, found, false);
}

void BluetoothDeviceModelPrivate::updateDevice(const BluetoothDevice &device, bool foundInScan, bool onlyUpdate)
{
    int row = 0;
    foreach (BluetoothDevice *known, devices) {
        if (*known == device) {
            if (onlyUpdate) {
                QModelIndex first = model->index(row, 0);
                QModelIndex last = model->index(row, BluetoothDeviceModel::ColumnCount - 1);
                emit model->dataChanged(first, last);
                return;
            }
            removeDevice(*known);
            break;
        }
        row++;
    }
    if (!adapter->isPowered() && !device.isPaired() && !device.isBlocked()) {
        return;
    }
    if (!foundInScan && !device.isPaired() && !device.isBlocked()) {
        return;
    }
    if (!filterDevice(device)) {
        return;
    }
    foreach (BluetoothDevice *known, hiddenDevices) {
        if (*known == device && !device.path().isEmpty()) {
            hiddenDevices.removeAll(known);
            delete known;
            break;
        }
    }
    BluetoothDevice *added = new BluetoothDevice(device);
    connect(added, SIGNAL(propertyChanged(QString)), this, SLOT(devicePropertyChanged(QString)));
    row = 0;
    foreach (BluetoothDevice *known, devices) {
        if (deviceSortCmp(*known, *added) > 0) {
            break;
        }
        row++;
    }
    model->beginInsertRows(QModelIndex(), row, row);
    devices.insert(row, added);
    model->endInsertRows();
}

void BluetoothDeviceModel::setFilter(QMap<QString, QVariant> filter)
{
    d_ptr->filter = filter;
    foreach (BluetoothDevice *known, d_ptr->devices) {
        BluetoothDevice device(*known);
        d_ptr->updateDevice(device, true, false);
    }
}

bool BluetoothDeviceModelPrivate::filterDevice(const BluetoothDevice &device)
{
    if (filter.isEmpty()) {
        return true;
    }
    bool classMatch = false;
    bool serviceMatch = false;
    bool uuidMatch = false;
    for (QVariantMap::iterator i = filter.begin(); i != filter.end(); ++i) {
        QByteArray name = i.key().toAscii();
        QVariant deviceValue = device.property(name);
        QVariant filterValue = i.value();
        if (i.key() == "uuids") {
            foreach (const QString &uuid, filterValue.toStringList()) {
                if (deviceValue.toStringList().contains(uuid)) {
                    uuidMatch = true;
                    break;
                }
            }
        }
        if (i.key() == "serviceClass") {
            serviceMatch = deviceValue.toInt() & filterValue.toInt();
        }
        if (i.key() == "majorClass") {
            if (deviceValue.toInt() != filterValue.toInt()) {
                classMatch = false;
                break;
            }
            classMatch = true;
        }
        if (i.key() == "classOfDevice") {
            // major and minor device class, without the service bits
            if ((device.classOfDevice() ^ filterValue.toInt()) & 0x1ffc) {
                classMatch = false;
                break;
            }
            classMatch = true;
        }
    }
    return classMatch || uuidMatch || serviceMatch;
}

void BluetoothDeviceModelPrivate::removeDevice(const BluetoothDevice &device)
{
    BluetoothDevice *removed = 0;
    uint row = 0;
    foreach (BluetoothDevice *known, devices) {
        if (*known == device) {
            removed = known;
            break;
        }
        row++;
    }
    if (removed) {
        model->beginRemoveRows(QModelIndex(), row, row);
        devices.removeAt(row);
        model->endRemoveRows();
        if (removed->path().isEmpty()) {
            delete removed;
        } else {
            hiddenDevices.append(removed);
        }
    }
}

bool BluetoothDeviceModelPrivate::hasDeviceChanged(const BluetoothDevice &known, const BluetoothDevice &device) const
{
    return known.name() != device.name()
        || known.isPaired() != device.isPaired()
        || known.isBlocked() != device.isBlocked()
        || known.isConnected() != device.isConnected()
        || known.isTrusted() != device.isTrusted()
        || known.rssi() != device.rssi()
        || known.uuids() != device.uuids();
}

QModelIndex BluetoothDeviceModelPrivate::activeDeviceIndex() const
{
    if (pairingDevice) {
        for (int i = 0; i < devices.count(); i++) {
            if (devices.at(i)->address() == pairingDevice->address()) {
                QModelIndex index = model->index(i, BluetoothDeviceModel::ActiveColumn);
                return index;
            }
        }
    }
    return QModelIndex();
}

void BluetoothDeviceModelPrivate::deletePairingDevice()
{
    deletingPairingDevice = true;
    QModelIndex index = activeDeviceIndex();
    delete pairingDevice;
    pairingDevice = 0;
    if (index.isValid()) {
        emit model->dataChanged(index, index);
    }
    deletingPairingDevice = false;
}

void BluetoothDeviceModel::setPairingDevice(const BluetoothDevice *device)
{
    if (device) {
        delete d_ptr->pairingDevice;
        d_ptr->pairingDevice = new BluetoothDevice(*device);
        QModelIndex index = d_ptr->activeDeviceIndex();
        if (index.isValid()) {
            emit dataChanged(index, index);
        }
    }
}

void BluetoothDeviceModelPrivate::adapterDisappeared()
{
    model->beginRemoveRows(QModelIndex(), 0, model->rowCount());
    foreach (BluetoothDevice *device, devices) {
        delete device;
    }
    devices.clear();
    foreach (BluetoothDevice *device, hiddenDevices) {
        delete device;
    }
    hiddenDevices.clear();
    model->endRemoveRows();
}

QVariant BluetoothDeviceModel::data(const QModelIndex &index, int role) const
{
    int row = index.row();
    int column = index.column();
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (row >= d_ptr->devices.count()) {
        return QVariant();
    }
    if (column < 0 || column >= d_ptr->headers.count()) {
        return QVariant();
    }
    BluetoothDevice *device = d_ptr->devices[row];
    switch (column) {
    case ClassOfDeviceColumn:
        return device->classOfDevice();
    case NameColumn:
        return device->name();
    case PairedColumn:
        return device->isPaired();
    case TrustedColumn:
        return device->isTrusted();
    case ConnectedColumn:
        return device->isConnected();
    case ConnectableColumn:
        if (device->isPaired()) {
            return BluetoothConnectionManager::isConnectable(*device);
        }
        return false;
    case ActiveColumn:
        return d_ptr->pairingDevice && d_ptr->pairingDevice->address() == device->address();
    case BlockedColumn:
        return device->isBlocked();
    case AddressColumn:
        return device->address();
    }
    return QVariant();
}

BluetoothDeviceModelPrivate::~BluetoothDeviceModelPrivate()
{
    foreach (BluetoothDevice *device, devices) {
        delete device;
    }
    foreach (BluetoothDevice *device, hiddenDevices) {
        delete device;
    }
    delete pairingDevice;
}

// Blocked devices come last, paired devices first. The others are sorted by signal strength, then by name.
int BluetoothDeviceModelPrivate::deviceSortCmp(const BluetoothDevice &left, const BluetoothDevice &right)
{
    if (!left.isBlocked() && right.isBlocked()) {
        return -1;
    }
    if (left.isBlocked() && !right.isBlocked()) {
        return 1;
    }
    if (left.isPaired() && !right.isPaired()) {
        return -1;
    }
    if (!left.isPaired() && right.isPaired()) {
        return 1;
    }
    if (!left.isPaired() || !right.isPaired()) {
        if (left.rssi() > right.rssi()) {
            return -1;
        }
        if (left.rssi() < right.rssi()) {
            return 1;
        }
    }
    QString leftName = left.name();
    QString rightName = right.name();
    if (leftName < rightName) {
        return -1;
    }
    if (leftName > rightName) {
        return 1;
    }
    return 0;
}

BluetoothDeviceModel::~BluetoothDeviceModel()
{
    delete d_ptr;
}

QVariant BluetoothDeviceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    Q_UNUSED(orientation);
    if (role == Qt::DisplayRole && section < d_ptr->headers.count()) {
        return d_ptr->headers.at(section);
    }
    return QVariant();
}

int BluetoothDeviceModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid() || !d_ptr) {
        return 0;
    }
    return d_ptr->devices.count();
}

int BluetoothDeviceModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return d_ptr->headers.count();
}

BluetoothDevice *BluetoothDeviceModel::deviceFromList(int row)
{
    return d_ptr->devices.at(row);
}

const BluetoothDevice *BluetoothDeviceModel::pairingDevice() const
{
    return d_ptr->pairingDevice;
}

BluetoothAdapter *BluetoothDeviceModel::adapter()
{
    return d_ptr->adapter;
}

bool BluetoothDeviceModel::isDeletingPairingDevice() const
{
    return d_ptr->deletingPairingDevice;
}

}
