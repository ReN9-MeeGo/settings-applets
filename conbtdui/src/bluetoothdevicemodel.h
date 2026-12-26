#ifndef BLUETOOTHDEVICEMODEL_H
#define BLUETOOTHDEVICEMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QAbstractTableModel>
#include <QMap>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>
#include <Qt>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;

class BluetoothDeviceModelPrivate;

class BluetoothDeviceModel : public QAbstractTableModel    // sizeof 0xc
{
    Q_OBJECT

public:
    BluetoothDeviceModel(BluetoothAdapter *, QObject *);
    virtual ~BluetoothDeviceModel();
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;
    virtual QVariant headerData(int, Qt::Orientation, int) const;

public:
    void setFilter(QMap<QString, QVariant>);
    void setPairingDevice(const BluetoothDevice *);
    bool isDeletingPairingDevice() const;
    void adapter();    // ?
    const BluetoothDevice *pairingDevice() const;
    void deviceFromList(int);    // ?

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceModel)
    BluetoothDeviceModelPrivate *d_ptr;
};

}

#endif
