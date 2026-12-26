#ifndef BLUETOOTHDEVICEMODEL_H
#define BLUETOOTHDEVICEMODEL_H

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
    // the names of the values are guesses, see the header texts in the constructor
    enum Column {
        ClassOfDeviceColumn,
        NameColumn,
        PairedColumn,
        TrustedColumn,
        ConnectedColumn,
        ConnectableColumn,
        ActiveColumn,
        BlockedColumn,
        AddressColumn,
        ColumnCount
    };

    BluetoothDeviceModel(BluetoothAdapter *adapter, QObject *parent = 0);
    virtual ~BluetoothDeviceModel();
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;

public:
    void setFilter(QMap<QString, QVariant> filter);
    void setPairingDevice(const BluetoothDevice *device);
    bool isDeletingPairingDevice() const;
    BluetoothAdapter *adapter();
    const BluetoothDevice *pairingDevice() const;
    BluetoothDevice *deviceFromList(int row);

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceModel)
    BluetoothDeviceModelPrivate *d_ptr;    // 0x8
};

}

#endif
