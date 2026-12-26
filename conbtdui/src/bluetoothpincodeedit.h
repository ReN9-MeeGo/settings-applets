#ifndef BLUETOOTHPINCODEEDIT_H
#define BLUETOOTHPINCODEEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MTextEdit>

class MWidget;

namespace ConnUi {

class BluetoothPinCodeEdit : public MTextEdit    // sizeof 0x20
{
    Q_OBJECT

public:
    enum BluetoothPasskeyType { BluetoothPasskeyType_0 };    // values unknown

public:
    BluetoothPinCodeEdit(BluetoothPinCodeEdit::BluetoothPasskeyType, MWidget *);
    virtual ~BluetoothPinCodeEdit();

public:
    void validateInput();    // ?

private:
    // members: see notes
};

}

#endif
