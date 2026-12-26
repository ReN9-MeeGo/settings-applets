#ifndef NFCBLUETOOTHHANDOVERINFO_H
#define NFCBLUETOOTHHANDOVERINFO_H

#include <QVariant>

namespace ConnUi {

class BluetoothDevice;
class NfcBluetoothHandoverInfoPrivate;

class NfcBluetoothHandoverInfo
{

public:
    explicit NfcBluetoothHandoverInfo(const QVariant &);
    ~NfcBluetoothHandoverInfo();

public:
    BluetoothDevice device() const;
    QString deviceAddress() const;

private:
    NfcBluetoothHandoverInfoPrivate *d_ptr;    // 0x0
};

}

#endif
