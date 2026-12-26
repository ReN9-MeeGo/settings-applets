#ifndef BLUETOOTHDEVICESELECTOR_P_H
#define BLUETOOTHDEVICESELECTOR_P_H

#include <QObject>
#include <QVariantList>
#include "bluetoothdevice.h"
#include "bluetoothdeviceinfoutils.h"

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDeviceSelectionSheet;
class BluetoothDeviceSelector;
class ConnectivityDialogServerInterface;
class SwitchBluetoothOnConfirmation;

class BluetoothDeviceSelectorPrivate : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    BluetoothDeviceSelectorPrivate(BluetoothDeviceSelector *selector, ConnectivityDialogServerInterface *dialogServer);
    virtual ~BluetoothDeviceSelectorPrivate();

public slots:
    void pairingFinished();
    void bluetoothOnDialogAccepted();
    void bluetoothOnDialogRejected();
    void deviceSelectionFinished(const BluetoothDevice &device);
    void sheetCanceled();

public:
    void processRequest();
    void startPairing();

public:
    BluetoothDeviceSelector *selector;                    // 0x8
    ConnectivityDialogServerInterface *dialogServer;      // 0xc
    SwitchBluetoothOnConfirmation *confirmation;          // 0x10
    BluetoothAdapter *adapter;                            // 0x14
    QVariantList request;                                 // 0x18
    BluetoothDeviceSelectionSheet *sheet;                 // 0x1c
    BluetoothDevice device;                               // 0x20
    bool pending;                                         // 0x2c
    BluetoothDeviceInfoUtils::BondingMode bondingMode;    // 0x30
};

}

#endif
