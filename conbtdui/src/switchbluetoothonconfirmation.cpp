#include "switchbluetoothonconfirmation.h"

namespace ConnUi {

SwitchBluetoothOnConfirmation::SwitchBluetoothOnConfirmation()
    : MMessageBox(qtTrId("qtn_offl_blueactive_title"), qtTrId("qtn_offl_blueactive"), M::YesButton | M::NoButton)
{
}

SwitchBluetoothOnConfirmation::~SwitchBluetoothOnConfirmation()
{
}

}
