#ifndef BLUETOOTHDEVICELIST_H
#define BLUETOOTHDEVICELIST_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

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
    BluetoothDeviceListCellCreator(QItemSelectionModel *, BluetoothDeviceListPrivate *);
    virtual ~BluetoothDeviceListCellCreator();
    virtual MWidget *createCell(const QModelIndex &, MWidgetRecycler &) const;
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

public:
    void createContentItem(MWidgetRecycler &, const QString &) const;    // ?
    void updateContentItemMode(const QModelIndex &, MListItem *) const;    // ?

private:
    // members: see notes
};

class BluetoothDeviceList : public MList    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool immediateSelectionEnabled READ immediateSelectionEnabled WRITE setImmediateSelectionEnabled)

public:
    explicit BluetoothDeviceList(MWidget *);
    virtual ~BluetoothDeviceList();

signals:
    void bluetoothdeviceSelected(const BluetoothDevice &);
    void connectingStarted();
    void connectingStopped();

public:
    void setBluetoothDeviceModel(BluetoothDeviceModel *);
    void setScanFinished(bool);
    void hideBlockedDevices(bool);    // ?
    void selectedBluetoothDevice() const;    // ?
    void setImmediateSelectionEnabled(bool);
    bool immediateSelectionEnabled() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceList)
    BluetoothDeviceListPrivate *d_ptr;
};

}

#endif
