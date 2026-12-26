#ifndef BLUETOOTHSPAMCHECKER_H
#define BLUETOOTHSPAMCHECKER_H

#include <QObject>

namespace ConnUi {

class BluetoothDevice;

class BluetoothSpamCheckerPrivate;

class BluetoothSpamChecker : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit BluetoothSpamChecker(QObject *parent = 0);
    virtual ~BluetoothSpamChecker();

public slots:
    void rejectDevice(const BluetoothDevice &device);

public:
    bool isDeviceSpamming(const BluetoothDevice &) const;

private:
    Q_DECLARE_PRIVATE(BluetoothSpamChecker)
    BluetoothSpamCheckerPrivate *d_ptr;    // 0x8
};

}

#endif
