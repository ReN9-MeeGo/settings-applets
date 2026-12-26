#ifndef NFCBLUETOOTHHANDOVERINFO_H
#define NFCBLUETOOTHHANDOVERINFO_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QVariant>

namespace ConnUi {

class NfcBluetoothHandoverInfo
{

public:
    explicit NfcBluetoothHandoverInfo(const QVariant &);
    ~NfcBluetoothHandoverInfo();

public:
    void device() const;    // ?
    void deviceAddress() const;    // ?

private:
    // members: see notes
};

}

#endif
