#include "switchwlanonconfirmation.h"
#include <offlinemode.h>
#include <MLocale>

namespace ConnUi {

SwitchWlanOnConfirmation::SwitchWlanOnConfirmation()
    : MMessageBox(title(), confirmationQuestion(), M::YesButton | M::NoButton)
{
}

SwitchWlanOnConfirmation::~SwitchWlanOnConfirmation()
{
}

QString SwitchWlanOnConfirmation::confirmationQuestion() const
{
    OfflineMode offlineMode;
    if (offlineMode.currentStatus() == OfflineMode::On) {
        return qtTrId("qtn_offl_wlanactive");
    }
    return qtTrId("qtn_conn_ic_is_off");
}

QString SwitchWlanOnConfirmation::title() const
{
    OfflineMode offlineMode;
    if (offlineMode.currentStatus() == OfflineMode::On) {
        //% "Activate WLAN?"
        return qtTrId("qtn_offl_wlanactive_title");
    }
    //% "Switch WLAN on?"
    return qtTrId("qtn_conn_ic_switch_on");
}

}
