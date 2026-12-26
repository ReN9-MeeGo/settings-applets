#ifndef BLUETOOTHPINCODESHEET_H
#define BLUETOOTHPINCODESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "bluetoothpincodeedit.h"
#include "simplesheet.h"

namespace ConnUi {

class BluetoothPinCodeSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT
    Q_PROPERTY(QString pinCode READ pinCode WRITE setPinCode)
    Q_PROPERTY(bool trusted READ isTrusted)

public:
    BluetoothPinCodeSheet(QString, BluetoothPinCodeEdit::BluetoothPasskeyType);
    virtual ~BluetoothPinCodeSheet();
    virtual void done(bool);    // ?
    virtual void createContent();    // ?

public:
    QString pinCode() const;
    void setPinCode(const QString &);
    bool isTrusted() const;
    void setReadOnly(bool);

private:
    // members: see notes
};

}

#endif
