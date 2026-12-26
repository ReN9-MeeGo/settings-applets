#ifndef BLUETOOTHCONFIRMATIONSHEET_H
#define BLUETOOTHCONFIRMATIONSHEET_H

#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class BluetoothConfirmationSheetPrivate;

class BluetoothConfirmationSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT

public:
    BluetoothConfirmationSheet(QString, unsigned int, bool);
    virtual ~BluetoothConfirmationSheet();
    virtual void createContent();

public:
    bool isTrusted() const;

private:
    Q_DECLARE_PRIVATE(BluetoothConfirmationSheet)
    BluetoothConfirmationSheetPrivate *d_ptr;    // 0x20
};

}

#endif
