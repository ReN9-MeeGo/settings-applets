#include "nfcenabledialog.h"
#include <offlinemode.h>

namespace ConnUi {

NfcEnableDialog::NfcEnableDialog()
    : MMessageBox(title(), text(), M::YesButton | M::NoButton)
{
}

QString NfcEnableDialog::title() const
{
    OfflineMode offlineMode;
    if (offlineMode.currentStatus() == OfflineMode::On) {
        return qtTrId("qtn_nfc_start_flightmode_tit");
    }
    return qtTrId("qtn_nfc_enablenfc_tit");
}

QString NfcEnableDialog::text() const
{
    OfflineMode offlineMode;
    if (offlineMode.currentStatus() == OfflineMode::On) {
        return qtTrId("qtn_nfc_start_flightmode");
    }
    return qtTrId("qtn_nfc_enablenfc_text");
}

}
