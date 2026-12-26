#ifndef BLUETOOTHDEVICEUIMODEL_H
#define BLUETOOTHDEVICEUIMODEL_H

#include <QAbstractProxyModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>

namespace ConnUi {

class BluetoothDeviceModel;

class BluetoothDeviceUiModel;

class BluetoothDeviceUiModelPrivate    // sizeof 0x28
{
public:
    void findFirstNotPairedDevice() const;
    void findFirstBlockedDevice() const;
    bool isBlockedDevicesGroupVisible() const;
    bool isPairedDevicesGroupVisible() const;
    int otherGroupRow() const { return isPairedDevicesGroupVisible() ? 1 : 0; }
    int blockedGroupRow() const { return isPairedDevicesGroupVisible() ? 2 : 1; }

    BluetoothDeviceUiModel *model;          // 0x0
    BluetoothDeviceModel *sourceModel;      // 0x4
    mutable int firstNotPairedDevice;       // 0x8, source row or -1
    mutable int firstBlockedDevice;         // 0xc, source row or -1
    mutable bool pairedDevicesVisible;      // 0x10
    bool scanFinished;                      // 0x11
    // only the addresses of the group objects are used, as internal pointers of the indexes
    QObject *rootGroup;                     // 0x14
    QObject *pairedGroup;                   // 0x18
    QObject *otherGroup;                    // 0x1c
    QObject *blockedGroup;                  // 0x20
    bool blockedDevicesHidden;              // 0x24
};

class BluetoothDeviceUiModel : public QAbstractProxyModel    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool scanFinished READ isScanFinished WRITE setScanFinished)

public:
    BluetoothDeviceUiModel(BluetoothDeviceModel *model, QObject *parent = 0);
    virtual ~BluetoothDeviceUiModel();
    virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const;
    virtual QModelIndex parent(const QModelIndex &child) const;
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &proxyIndex, int role = Qt::DisplayRole) const;
    virtual QModelIndex mapToSource(const QModelIndex &proxyIndex) const;
    virtual QModelIndex mapFromSource(const QModelIndex &sourceIndex) const;

private slots:
    void sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight);
    void sourceRowsInserted(const QModelIndex &parent, int start, int end);
    void sourceRowsRemoved(const QModelIndex &parent, int start, int end);

public:
    QModelIndex mapFromSource(int sourceRow) const;
    void setScanFinished(bool finished);
    void hideBlockedDevices(bool hide);
    bool isScanFinished() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceUiModel)
    BluetoothDeviceUiModelPrivate *d_ptr;    // 0x8
};

}

#endif
