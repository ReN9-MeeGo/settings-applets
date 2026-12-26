#ifndef BLUETOOTHDEVICEUIMODEL_H
#define BLUETOOTHDEVICEUIMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QAbstractProxyModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>

namespace ConnUi {

class BluetoothDeviceModel;

class BluetoothDeviceUiModelPrivate
{

public:
    void findFirstNotPairedDevice() const;    // ?
    void findFirstBlockedDevice() const;    // ?
    void isBlockedDevicesGroupVisible() const;    // ?
    void isPairedDevicesGroupVisible() const;    // ?

private:
    // members: see notes
};

class BluetoothDeviceUiModel : public QAbstractProxyModel    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool scanFinished READ scanFinished WRITE setScanFinished)

public:
    BluetoothDeviceUiModel(BluetoothDeviceModel *, QObject *);
    virtual ~BluetoothDeviceUiModel();
    virtual QModelIndex index(int, int, const QModelIndex &) const;
    virtual QModelIndex parent(const QModelIndex &) const;
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;
    virtual QModelIndex mapToSource(const QModelIndex &) const;
    virtual QModelIndex mapFromSource(const QModelIndex &) const;

private slots:
    void sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight);
    void sourceRowsInserted(const QModelIndex &parent, int start, int end);
    void sourceRowsRemoved(const QModelIndex &parent, int start, int end);

public:
    void mapFromSource(int) const;    // ?
    void setScanFinished(bool);
    void hideBlockedDevices(bool);    // ?
    void isScanFinished() const;    // ?

private:
    // members: see notes
};

}

#endif
