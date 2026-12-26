#ifndef BLUETOOTHAUTHORIZATIONDIALOG_H
#define BLUETOOTHAUTHORIZATIONDIALOG_H

#include <MMessageBox>
#include <QString>

class BluetoothAuthorizationDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit BluetoothAuthorizationDialog(QString &);
    virtual ~BluetoothAuthorizationDialog() {}
};

#endif
