#ifndef BLUETOOTHMYDEVICEPANEL_H
#define BLUETOOTHMYDEVICEPANEL_H

#include "simpleframe.h"

namespace ConnUi {

class BluetoothAdapter;

class BluetoothMyDevicePanelPrivate;

class BluetoothMyDevicePanel : public SimpleFrame    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit BluetoothMyDevicePanel(BluetoothAdapter *);
    virtual ~BluetoothMyDevicePanel();

signals:
    void deviceNameChangeRequested();

private:
    Q_DECLARE_PRIVATE(BluetoothMyDevicePanel)
    BluetoothMyDevicePanelPrivate *d_ptr;    // 0x20
};

}

#endif
