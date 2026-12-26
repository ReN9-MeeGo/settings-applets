#include "bluetoothauthorizationdialog.h"

BluetoothAuthorizationDialog::BluetoothAuthorizationDialog(QString &name)
    : MMessageBox(qtTrId("qtn_conn_bt_connection_request"), qtTrId("qtn_conn_bt_connection_request_i").arg(name),
                  M::YesButton | M::NoButton)
{
}
