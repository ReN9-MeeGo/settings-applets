#include "nfcpairingdialog.h"
#include "bluetoothdeviceinfoutils.h"
#include <MButton>

namespace ConnUi {

NfcPairingDialog::NfcPairingDialog(uint cod)
    : MMessageBox(qtTrId("qtn_nfc_connect_tit"), qtTrId("qtn_nfc_connect_text"), M::OkButton | M::CancelButton)
{
    setIconId(BluetoothDeviceInfoUtils::codIconId(cod));
    button(M::OkButton)->setText(qtTrId("qtn_comm_command_yes"));
    button(M::CancelButton)->setText(qtTrId("qtn_comm_command_no"));
}

NfcPairingDialog::~NfcPairingDialog()
{
}

}
