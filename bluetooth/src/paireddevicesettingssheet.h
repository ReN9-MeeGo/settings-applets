#ifndef PAIREDDEVICESETTINGSSHEET_H
#define PAIREDDEVICESETTINGSSHEET_H

#include "bluetoothdevice.h"
#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;
class PairedDeviceSettingsView;

class PairedDeviceSettingsSheet : public SimpleSheet    // sizeof 0x34
{
    Q_OBJECT

public:
    PairedDeviceSettingsSheet(BluetoothDevice device, BluetoothAdapter *adapter);
    virtual ~PairedDeviceSettingsSheet();

public slots:
    virtual void accept();
    virtual void reject();

public:
    void initWidget();

private:
    BluetoothDevice device;    // 0x20
    BluetoothAdapter *adapter;    // 0x2c
    PairedDeviceSettingsView *view;    // 0x30
};

}

#endif
