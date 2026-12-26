#ifndef BLUETOOTHPINCODEEDIT_H
#define BLUETOOTHPINCODEEDIT_H

#include <MTextEdit>

class MWidget;

namespace ConnUi {

class BluetoothPinCodeEditPrivate;

class BluetoothPinCodeEdit : public MTextEdit    // sizeof 0x20
{
    Q_OBJECT

public:
    enum BluetoothPasskeyType { TextPasskey, NumericPasskey };

public:
    BluetoothPinCodeEdit(BluetoothPinCodeEdit::BluetoothPasskeyType, MWidget *);
    virtual ~BluetoothPinCodeEdit();

public:
    bool validateInput();

private:
    Q_DECLARE_PRIVATE(BluetoothPinCodeEdit)
    BluetoothPinCodeEditPrivate *d_ptr;    // 0x1c
};

}

#endif
