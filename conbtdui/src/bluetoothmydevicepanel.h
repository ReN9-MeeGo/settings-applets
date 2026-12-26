#ifndef BLUETOOTHMYDEVICEPANEL_H
#define BLUETOOTHMYDEVICEPANEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simpleframe.h"

namespace ConnUi {

class BluetoothAdapter;

class BluetoothMyDevicePanel : public SimpleFrame    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit BluetoothMyDevicePanel(BluetoothAdapter *);
    virtual ~BluetoothMyDevicePanel();

signals:
    void deviceNameChangeRequested();

private:
    // members: see notes
};

}

#endif
