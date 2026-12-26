#ifndef BLUETOOTHDEVICEMODEL_P_H
#define BLUETOOTHDEVICEMODEL_P_H

#include <QObject>
#include <QList>
#include <QModelIndex>
#include <QString>
#include <QStringList>
#include <QVariant>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;
class BluetoothDeviceModel;

class BluetoothDeviceModelPrivate : public QObject    // sizeof 0x28
{
    Q_OBJECT

public:
    BluetoothDeviceModelPrivate(BluetoothDeviceModel *model, BluetoothAdapter *adapter);
    virtual ~BluetoothDeviceModelPrivate();

public slots:
    void updateDevice(const BluetoothDevice &device, bool foundInScan = true, bool onlyUpdate = false);
    void deviceDiscovered(const BluetoothDevice &device);
    void deviceCreated(const BluetoothDevice &device);
    void deviceRemoved(const BluetoothDevice &device);
    void removeDevice(const BluetoothDevice &device);
    void devicePropertyChanged(const QString &property);
    void adapterPropertyChanged(const QString &property);
    void adapterDisappeared();
    void adapterAppeared();

public:
    void loadPairedDevices();
    bool filterDevice(const BluetoothDevice &device);
    bool hasDeviceChanged(const BluetoothDevice &known, const BluetoothDevice &device) const;
    void deletePairingDevice();
    QModelIndex activeDeviceIndex() const;
    int deviceSortCmp(const BluetoothDevice &left, const BluetoothDevice &right);

    QVariantMap filter;                          // 0x8
    BluetoothDeviceModel *model;                 // 0xc
    BluetoothAdapter *adapter;                   // 0x10
    QStringList headers;                         // 0x14
    QList<BluetoothDevice *> devices;            // 0x18
    QList<BluetoothDevice *> hiddenDevices;      // 0x1c, known to BlueZ but not in the list
    BluetoothDevice *pairingDevice;              // 0x20
    bool deletingPairingDevice;                  // 0x24
};

}

#endif
