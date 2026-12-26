#include "nfcsharingselectiondialog.h"
#include <MButton>

namespace ConnUi {

NfcSharingSelectionDialog::NfcSharingSelectionDialog(SelectionType type)
    : MMessageBox(qtTrId("qtn_nfc_selecttoshare_tit"), M::OkButton | M::CancelButton)
{
    if (type == ImageSelection) {
        setText(qtTrId("qtn_nfc_selecttoshare_img_text"));
    } else {
        setText(qtTrId("qtn_nfc_selecttoshare_contact_text"));
    }
    button(M::OkButton)->setText(qtTrId("qtn_comm_command_continue"));
}

NfcSharingSelectionDialog::~NfcSharingSelectionDialog()
{
}

}
