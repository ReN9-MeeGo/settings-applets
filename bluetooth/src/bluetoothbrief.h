#ifndef BLUETOOTHBRIEF_H
#define BLUETOOTHBRIEF_H

#include <DcpBrief>

namespace ConnUi {

class BluetoothBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit BluetoothBrief(int partId);
    virtual ~BluetoothBrief();
};

}

#endif
