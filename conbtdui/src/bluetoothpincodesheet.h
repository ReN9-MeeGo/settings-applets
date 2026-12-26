#ifndef BLUETOOTHPINCODESHEET_H
#define BLUETOOTHPINCODESHEET_H

#include <QString>
#include "bluetoothpincodeedit.h"
#include "simplesheet.h"

namespace ConnUi {

class BluetoothPinCodeSheetPrivate;

class BluetoothPinCodeSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT
    Q_PROPERTY(QString pinCode READ pinCode WRITE setPinCode)
    Q_PROPERTY(bool trusted READ isTrusted)

public:
    BluetoothPinCodeSheet(QString, BluetoothPinCodeEdit::BluetoothPasskeyType);
    virtual ~BluetoothPinCodeSheet();
    virtual void done(bool accepted);
    virtual void createContent();

public:
    QString pinCode() const;
    void setPinCode(const QString &);
    bool isTrusted() const;
    void setReadOnly(bool);

private:
    Q_DECLARE_PRIVATE(BluetoothPinCodeSheet)
    BluetoothPinCodeSheetPrivate *d_ptr;    // 0x20
};

}

#endif
