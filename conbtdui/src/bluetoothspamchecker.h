#ifndef BLUETOOTHSPAMCHECKER_H
#define BLUETOOTHSPAMCHECKER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class BluetoothDevice;

class BluetoothSpamChecker : public QObject
{
    Q_OBJECT

public:
    explicit BluetoothSpamChecker(QObject *);
    virtual ~BluetoothSpamChecker();

public slots:
    void rejectDevice(const BluetoothDevice &device);

public:
    void isDeviceSpamming(const BluetoothDevice &) const;    // ?

private:
    // members: see notes
};

}

#endif
