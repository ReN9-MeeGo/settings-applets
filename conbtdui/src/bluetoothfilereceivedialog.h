#ifndef BLUETOOTHFILERECEIVEDIALOG_H
#define BLUETOOTHFILERECEIVEDIALOG_H

#include <MMessageBox>
#include <QString>

namespace ConnUi {

class BluetoothDevice;

class BluetoothFileReceiveDialogPrivate;

class BluetoothFileReceiveDialog : public MMessageBox    // sizeof 0x20
{
    Q_OBJECT

public:
    BluetoothFileReceiveDialog(const BluetoothDevice &, const QString &);
    virtual ~BluetoothFileReceiveDialog();

private:
    Q_DECLARE_PRIVATE(BluetoothFileReceiveDialog)
    BluetoothFileReceiveDialogPrivate *d_ptr;    // 0x1c
};

}

#endif
