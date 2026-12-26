#ifndef BLUETOOTHDEVICELIST_H
#define BLUETOOTHDEVICELIST_H

#include <MAbstractCellCreator>
#include <MList>
#include <QModelIndex>
#include <QString>
#include "bluetoothdevicelist_p.h"

class MListItem;
class MWidget;
class MWidgetRecycler;
class QItemSelectionModel;

namespace ConnUi {

class BluetoothDevice;
class BluetoothDeviceListPrivate;
class BluetoothDeviceModel;

class BluetoothDeviceListCellCreator : public MAbstractCellCreator<BluetoothDeviceContentItem>    // sizeof 0x1c
{
public:
    BluetoothDeviceListCellCreator(QItemSelectionModel *selectionModel, BluetoothDeviceListPrivate *list);
    virtual ~BluetoothDeviceListCellCreator();
    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;

private:
    BluetoothDeviceContentItem *createContentItem(MWidgetRecycler &recycler, const QString &type) const;
    void updateContentItemMode(const QModelIndex &index, MListItem *item) const;

    QItemSelectionModel *selectionModel;    // 0x14
    BluetoothDeviceListPrivate *list;       // 0x18
};

class BluetoothDeviceList : public MList    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool immediateSelectionEnabled READ immediateSelectionEnabled WRITE setImmediateSelectionEnabled)

public:
    explicit BluetoothDeviceList(MWidget *parent);
    virtual ~BluetoothDeviceList();

signals:
    void bluetoothdeviceSelected(const BluetoothDevice &device);
    void connectingStarted();
    void connectingStopped();

public:
    void setBluetoothDeviceModel(BluetoothDeviceModel *model);
    void setScanFinished(bool finished);
    void hideBlockedDevices(bool hide);
    BluetoothDevice selectedBluetoothDevice() const;
    void setImmediateSelectionEnabled(bool enabled);
    bool immediateSelectionEnabled() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceList)
    BluetoothDeviceListPrivate *d_ptr;    // 0x1c
};

}

#endif
