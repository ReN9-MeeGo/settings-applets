#ifndef BLUETOOTHPAIRINGPROCESSHANDLER_H
#define BLUETOOTHPAIRINGPROCESSHANDLER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class MSceneWindow;

namespace ConnUi {

class BluetoothDevice;
class BluetoothPairingProcess;

class BluetoothPairingProcessHandler : public QObject    // sizeof 0x3c
{
    Q_OBJECT

public:
    BluetoothPairingProcessHandler(BluetoothPairingProcess *, const BluetoothDevice &, const QString &);
    virtual ~BluetoothPairingProcessHandler();

private slots:
    void pinCodeRequested(const BluetoothDevice &device);
    void passkeyRequested(const BluetoothDevice &device);
    void confirmationRequested(const BluetoothDevice &device, uint passkey);
    void cancel();
    void deviceCreated(const BluetoothDevice &);
    void deviceCreationFailed(const QString &);
    void sheetFinished();
    void hideWindows();
    void showPinCodeSheet();
    void showConfirmationSheet(uint passkey, bool showPasskey = bool());

public:
    void startLegacyPairing();    // ?
    void autoConnect(const BluetoothDevice &);    // ?
    void startSspPairing();    // ?
    void startAutoPairing();    // ?
    void startLegacyPairingWithProvidedPinCode();    // ?
    void hideWindow(MSceneWindow *);    // ?
    void showWindow(MSceneWindow *);    // ?

private:
    // members: see notes
};

}

#endif
