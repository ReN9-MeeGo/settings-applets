#include "bluetoothfilereceivedialog.h"
#include "bluetoothdevice.h"

namespace ConnUi {

struct BluetoothFileReceiveDialogPrivate
{
    BluetoothFileReceiveDialogPrivate(const BluetoothDevice &device) : device(device) {}

    BluetoothDevice device;
    QString fileName;
};

BluetoothFileReceiveDialog::BluetoothFileReceiveDialog(const BluetoothDevice &device, const QString &fileName)
    : MMessageBox(qtTrId("qtn_conn_bt_receive_file"),
                  qtTrId("qtn_conn_bt_receive_info1").arg(device.name()).arg(fileName),
                  M::YesButton | M::NoButton),
      d_ptr(new BluetoothFileReceiveDialogPrivate(device))
{
    d_ptr->fileName = fileName;
    setIconId("icon-m-bluetooth");
}

BluetoothFileReceiveDialog::~BluetoothFileReceiveDialog()
{
    delete d_ptr;
    d_ptr = 0;
}

}
