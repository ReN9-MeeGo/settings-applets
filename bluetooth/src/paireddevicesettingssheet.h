#ifndef PAIREDDEVICESETTINGSSHEET_H
#define PAIREDDEVICESETTINGSSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "bluetoothdevice.h"
#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;

class PairedDeviceSettingsSheet : public SimpleSheet    // sizeof 0x34
{
    Q_OBJECT

public:
    PairedDeviceSettingsSheet(BluetoothDevice, BluetoothAdapter *);
    virtual ~PairedDeviceSettingsSheet();

public slots:
    virtual void accept();
    virtual void reject();

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
