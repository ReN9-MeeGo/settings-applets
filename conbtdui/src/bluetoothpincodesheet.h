#ifndef BLUETOOTHPINCODESHEET_H
#define BLUETOOTHPINCODESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "bluetoothpincodeedit.h"
#include "simplesheet.h"

namespace ConnUi {

class BluetoothPinCodeSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~BluetoothPinCodeSheetPrivate();

public slots:
    void pinCodeChanged();

private:
    // members: see notes
};

class BluetoothPinCodeSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT
    Q_PROPERTY(QString pinCode READ pinCode WRITE setPinCode)
    Q_PROPERTY(bool trusted READ trusted)

public:
    BluetoothPinCodeSheet(QString, BluetoothPinCodeEdit::BluetoothPasskeyType);
    virtual ~BluetoothPinCodeSheet();
    virtual void done(bool);    // ?
    virtual void createContent();    // ?

public:
    QString pinCode() const;
    void setPinCode(const QString &);
    void isTrusted() const;    // ?
    void setReadOnly(bool);

private:
    // members: see notes
};

}

#endif
