#ifndef MYDEVICESETTINGSSHEET_H
#define MYDEVICESETTINGSSHEET_H

#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;
class MyDeviceSettingsView;

class MyDeviceSettingsSheet : public SimpleSheet    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit MyDeviceSettingsSheet(BluetoothAdapter &adapter);
    virtual ~MyDeviceSettingsSheet();
    virtual void accept();
    virtual void reject();

public:
    void initWidget();

private:
    MyDeviceSettingsView *view;    // 0x20
    BluetoothAdapter &adapter;    // 0x24
};

}

#endif
