#ifndef BLUETOOTHPINCODEVALIDATOR_H
#define BLUETOOTHPINCODEVALIDATOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QValidator>
#include "bluetoothpincodeedit.h"

namespace ConnUi {

class BluetoothPinCodeValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT

public:
    BluetoothPinCodeValidator(BluetoothPinCodeEdit::BluetoothPasskeyType, QObject *);
    virtual ~BluetoothPinCodeValidator();
    virtual State validate(QString &, int &) const;

private:
    // members: see notes
};

}

#endif
