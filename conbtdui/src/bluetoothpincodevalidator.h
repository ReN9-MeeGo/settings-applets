#ifndef BLUETOOTHPINCODEVALIDATOR_H
#define BLUETOOTHPINCODEVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>
#include "bluetoothpincodeedit.h"

namespace ConnUi {

class BluetoothPinCodeValidatorPrivate;

class BluetoothPinCodeValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT

public:
    BluetoothPinCodeValidator(BluetoothPinCodeEdit::BluetoothPasskeyType, QObject *);
    virtual ~BluetoothPinCodeValidator();
    virtual State validate(QString &, int &) const;

private:
    Q_DECLARE_PRIVATE(BluetoothPinCodeValidator)
    BluetoothPinCodeValidatorPrivate *d_ptr;    // 0x8
};

}

#endif
