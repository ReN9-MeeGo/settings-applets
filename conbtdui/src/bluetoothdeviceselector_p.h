#ifndef BLUETOOTHDEVICESELECTOR_P_H
#define BLUETOOTHDEVICESELECTOR_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class BluetoothDevice;
class BluetoothDeviceSelector;
class ConnectivityDialogServerInterface;

class BluetoothDeviceSelectorPrivate : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    BluetoothDeviceSelectorPrivate(BluetoothDeviceSelector *, ConnectivityDialogServerInterface *);
    virtual ~BluetoothDeviceSelectorPrivate();

public slots:
    void pairingFinished();
    void bluetoothOnDialogAccepted();
    void bluetoothOnDialogRejected();
    void deviceSelectionFinished(const BluetoothDevice &device);
    void sheetCanceled();

public:
    void processRequest();    // ?
    void startPairing();    // ?

private:
    // members: see notes
};

}

#endif
