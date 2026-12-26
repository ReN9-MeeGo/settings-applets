#ifndef SWITCHBLUETOOTHONCONFIRMATION_H
#define SWITCHBLUETOOTHONCONFIRMATION_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class SwitchBluetoothOnConfirmation : public MMessageBox    // sizeof 0x1c
{
    Q_OBJECT

public:
    SwitchBluetoothOnConfirmation();
    virtual ~SwitchBluetoothOnConfirmation();

private:
    // members: see notes
};

}

#endif
