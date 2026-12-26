#ifndef BLUETOOTHBRIEF_H
#define BLUETOOTHBRIEF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpBrief>

namespace ConnUi {

class BluetoothBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit BluetoothBrief(int);
    virtual ~BluetoothBrief();

private:
    // members: see notes
};

}

#endif
