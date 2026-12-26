#ifndef BLUETOOTHCODEPANEL_H
#define BLUETOOTHCODEPANEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidgetController>

namespace ConnUi {

class BluetoothCodePanel : public MWidgetController    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit BluetoothCodePanel(unsigned int);
    virtual ~BluetoothCodePanel() {}

private:
    // members: see notes
};

}

#endif
