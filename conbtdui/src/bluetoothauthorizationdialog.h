#ifndef BLUETOOTHAUTHORIZATIONDIALOG_H
#define BLUETOOTHAUTHORIZATIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>
#include <QString>

class BluetoothAuthorizationDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit BluetoothAuthorizationDialog(QString &);
    virtual ~BluetoothAuthorizationDialog() {}

private:
    // members: see notes
};

#endif
