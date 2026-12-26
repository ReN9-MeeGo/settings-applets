#ifndef BLUETOOTHDEVICEMODEL_P_H
#define BLUETOOTHDEVICEMODEL_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;
class BluetoothDeviceModel;

class BluetoothDeviceModelPrivate : public QObject    // sizeof 0x28
{
    Q_OBJECT

public:
    BluetoothDeviceModelPrivate(BluetoothDeviceModel *, BluetoothAdapter *);
    virtual ~BluetoothDeviceModelPrivate();

public slots:
    void updateDevice(const BluetoothDevice &device, bool foundInScan = bool(), bool onlyUpdate = bool());
    void deviceDiscovered(const BluetoothDevice &device);
    void deviceCreated(const BluetoothDevice &device);
    void deviceRemoved(const BluetoothDevice &device);
    void removeDevice(const BluetoothDevice &device);
    void devicePropertyChanged(const QString &property);
    void adapterPropertyChanged(const QString &property);
    void adapterDisappeared();
    void adapterAppeared();

public:
    void loadPairedDevices();    // ?
    void filterDevice(const BluetoothDevice &);    // ?
    void hasDeviceChanged(const BluetoothDevice &, const BluetoothDevice &) const;    // ?
    void deletePairingDevice();    // ?
    void activeDeviceIndex() const;    // ?
    void deviceSortCmp(const BluetoothDevice &, const BluetoothDevice &);    // ?

private:
    // members: see notes
};

}

#endif
