#ifndef SWITCHBLUETOOTHONCONFIRMATION_H
#define SWITCHBLUETOOTHONCONFIRMATION_H

#include <MMessageBox>

namespace ConnUi {

class SwitchBluetoothOnConfirmation : public MMessageBox    // sizeof 0x1c
{
    Q_OBJECT

public:
    SwitchBluetoothOnConfirmation();
    virtual ~SwitchBluetoothOnConfirmation();
};

}

#endif
