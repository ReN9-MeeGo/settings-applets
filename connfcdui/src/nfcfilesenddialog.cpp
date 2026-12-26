#include "nfcfilesenddialog.h"
#include <MButton>

namespace ConnUi {

NfcFileSendDialog::NfcFileSendDialog()
    : MMessageBox(qtTrId("qtn_nfc_touchtoshare_tit"), qtTrId("qtn_nfc_touchtoshare_img_text"), M::CancelButton)
{
    button(M::CancelButton)->setText(qtTrId("qtn_comm_cancel"));
}

NfcFileSendDialog::~NfcFileSendDialog()
{
}

}
