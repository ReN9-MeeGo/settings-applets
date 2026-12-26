#ifndef BLUETOOTHFILERECEIVEDIALOG_H
#define BLUETOOTHFILERECEIVEDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QString>

namespace ConnUi {

class BluetoothDevice;

class BluetoothFileReceiveDialog : public MMessageBox
{
    Q_OBJECT

public:
    BluetoothFileReceiveDialog(const BluetoothDevice &, const QString &);
    virtual ~BluetoothFileReceiveDialog();

private:
    // members: see notes
};

}

#endif
