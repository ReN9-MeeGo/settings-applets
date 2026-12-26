#ifndef BLUETOOTHDEVICESELECTIONSHEET_P_H
#define BLUETOOTHDEVICESELECTIONSHEET_P_H

#include <QMap>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVariant>
#include "bluetoothadapter.h"
#include "bluetoothdevice.h"

class MLinearLayoutPolicy;

namespace ConnUi {

class BluetoothDeviceList;
class BluetoothDeviceModel;
class BluetoothDeviceSelectionSheet;

class BluetoothDeviceSelectionSheetPrivate : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    BluetoothDeviceSelectionSheetPrivate(BluetoothDeviceSelectionSheet *sheet, BluetoothAdapter *adapter);
    virtual ~BluetoothDeviceSelectionSheetPrivate();

public slots:
    void deviceSelectedFromList(const BluetoothDevice &device);
    void adapterPropertyChanged(const QString &property);
    void updateDiscovery();
    void sheetAppeared();

public:
    Q_DECLARE_PUBLIC(BluetoothDeviceSelectionSheet)
    BluetoothDeviceSelectionSheet *q_ptr;     // 0x8
    QPointer<BluetoothAdapter> adapter;       // 0xc
    BluetoothDeviceModel *model;              // 0x10
    BluetoothDeviceList *list;                // 0x14
    BluetoothDevice device;                   // 0x18, not used
    QMap<QString, QVariant> filter;           // 0x24
    MLinearLayoutPolicy *normalPolicy;        // 0x28
    MLinearLayoutPolicy *pendingPolicy;       // 0x2c
    bool appeared;                            // 0x30
    bool displayed;                           // 0x31
    bool discovering;                         // 0x32
};

}

#endif
