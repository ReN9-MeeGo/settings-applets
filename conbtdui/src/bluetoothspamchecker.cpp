#include "bluetoothspamchecker.h"
#include "bluetoothdevice.h"

namespace ConnUi {

struct BluetoothSpamCheckerPrivate
{
    BluetoothSpamCheckerPrivate() : device(0), rejections(0) {}
    ~BluetoothSpamCheckerPrivate() { delete device; }

    BluetoothDevice *device;
    int rejections;
};

static BluetoothSpamCheckerPrivate *instance = 0;
static int instanceCount = 0;

BluetoothSpamChecker::BluetoothSpamChecker(QObject *parent)
    : QObject(parent)
{
    if (!instance) {
        instance = new BluetoothSpamCheckerPrivate;
        d_ptr = instance;
        instanceCount = 1;
    } else {
        d_ptr = instance;
        instanceCount++;
    }
}

BluetoothSpamChecker::~BluetoothSpamChecker()
{
    if (instance) {
        if (--instanceCount == 0) {
            delete instance;
            instance = 0;
        }
        d_ptr = 0;
    }
}

bool BluetoothSpamChecker::isDeviceSpamming(const BluetoothDevice &device) const
{
    BluetoothSpamCheckerPrivate *d = d_ptr;
    if (d->device && *d->device == device && d->rejections > 2) {
        d->rejections = 0;
        return true;
    }
    return false;
}

// NONMATCHING: 28 instead of 29 instructions, a store pair and registers (bisim equal)
void BluetoothSpamChecker::rejectDevice(const BluetoothDevice &device)
{
    Q_D(BluetoothSpamChecker);
    if (d->device) {
        if (*d->device == device) {
            d->rejections++;
            return;
        }
        delete d->device;
    }
    d->device = new BluetoothDevice(device);
    d->rejections = 1;
}

}
