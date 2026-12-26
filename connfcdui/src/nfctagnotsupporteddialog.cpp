#include "nfctagnotsupporteddialog.h"

namespace ConnUi {

NfcTagNotSupportedDialog::NfcTagNotSupportedDialog(ErrorType type)
    : MMessageBox(QString(), M::OkButton)
{
    if (type != EmptyTagError) {
        setTitle(qtTrId("qtn_nfc_tags_fail_tit"));
        setText(qtTrId("qtn_nfc_tags_fail_text"));
    } else {
        setTitle(qtTrId("qtn_nfc_tags_empty_tit"));
        setText(qtTrId("qtn_nfc_tags_empty_text"));
    }
}

}
