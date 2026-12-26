#include "nfcfilesendpendingdialog.h"
#include <MButton>

namespace ConnUi {

NfcFileSendPendingDialog::NfcFileSendPendingDialog()
    : MMessageBox(qtTrId("qtn_nfc_waiting_dialog_tit"), qtTrId("qtn_nfc_waiting_dialog_text"), M::CancelButton)
{
    setProgressIndicatorVisible(true);
    button(M::CancelButton)->setText(qtTrId("qtn_comm_cancel"));
}

NfcFileSendPendingDialog::~NfcFileSendPendingDialog()
{
}

}
