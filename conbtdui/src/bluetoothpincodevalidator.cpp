#include "bluetoothpincodevalidator.h"

namespace ConnUi {

struct BluetoothPinCodeValidatorPrivate
{
    BluetoothPinCodeEdit::BluetoothPasskeyType type;
};

BluetoothPinCodeValidator::BluetoothPinCodeValidator(BluetoothPinCodeEdit::BluetoothPasskeyType type, QObject *parent)
    : QValidator(parent),
      d_ptr(new BluetoothPinCodeValidatorPrivate)
{
    d_ptr->type = type;
}

BluetoothPinCodeValidator::~BluetoothPinCodeValidator()
{
    delete d_ptr;
}

QValidator::State BluetoothPinCodeValidator::validate(QString &input, int &) const
{
    Q_D(const BluetoothPinCodeValidator);
    if (d->type == BluetoothPinCodeEdit::TextPasskey) {
        if (input.length() > 16) {
            return Invalid;
        }
        foreach (const QChar &c, input) {
            if (!c.isDigit() && !c.isLetter()) {
                return Invalid;
            }
        }
    } else {
        if (input.length() > 6) {
            return Invalid;
        }
        foreach (const QChar &c, input) {
            if (!c.isDigit()) {
                return Invalid;
            }
        }
    }
    return Acceptable;
}

}
