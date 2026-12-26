#ifndef BLUETOOTHCONFIRMATIONSHEET_H
#define BLUETOOTHCONFIRMATIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class BluetoothConfirmationSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT

public:
    BluetoothConfirmationSheet(QString, unsigned int, bool);
    virtual ~BluetoothConfirmationSheet();
    virtual void createContent();    // ?

public:
    void isTrusted() const;    // ?

private:
    // members: see notes
};

}

#endif
