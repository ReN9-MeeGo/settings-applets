#ifndef MYDEVICESETTINGSSHEET_H
#define MYDEVICESETTINGSSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;

class MyDeviceSettingsSheet : public SimpleSheet    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit MyDeviceSettingsSheet(BluetoothAdapter &);
    virtual ~MyDeviceSettingsSheet();
    virtual void accept();    // ?
    virtual void reject();    // ?

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
