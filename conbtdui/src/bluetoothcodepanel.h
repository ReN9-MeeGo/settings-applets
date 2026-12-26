#ifndef BLUETOOTHCODEPANEL_H
#define BLUETOOTHCODEPANEL_H

#include <MWidgetController>

namespace ConnUi {

class BluetoothCodePanel : public MWidgetController    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit BluetoothCodePanel(unsigned int);
    virtual ~BluetoothCodePanel() {}
};

}

#endif
