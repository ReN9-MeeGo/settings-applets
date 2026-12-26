#include "changetomanualdialog.h"

namespace ConnUi {

ChangeToManualDialog::ChangeToManualDialog()
    : MMessageBox(qtTrId("qtn_conn_ic_to_manual_title"), qtTrId("qtn_conn_ic_to_manual_info"),
                  M::YesButton | M::NoButton)
{
}

}
