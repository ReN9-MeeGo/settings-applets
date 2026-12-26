#ifndef BLUETOOTHPAIRINGPROCESSHANDLER_H
#define BLUETOOTHPAIRINGPROCESSHANDLER_H

#include <QObject>
#include <QString>

#include "bluetoothdevice.h"

class MSceneWindow;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothAgent;
class BluetoothConfirmationSheet;
class BluetoothConnectionManager;
class BluetoothPairingProcess;
class BluetoothPinCodeSheet;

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
    void showConfirmationSheet(uint passkey, bool showPasskey = true);

public:
    void startLegacyPairing();
    void autoConnect(const BluetoothDevice &);
    void startSspPairing();
    void startAutoPairing();
    void startLegacyPairingWithProvidedPinCode();
    void hideWindow(MSceneWindow *);
    void showWindow(MSceneWindow *);

    bool isFinished() const { return finished; }

private:
    friend class BluetoothPairingProcess;
    // the names of the values are guesses
    enum RequestType { NoRequest, PinCodeRequest, PasskeyRequest, ConfirmationRequest };

    void startPairing();

    BluetoothPairingProcess *process;                    // 0x8
    BluetoothDevice device;                              // 0xc
    BluetoothAgent *agent;                               // 0x18
    BluetoothAdapter *adapter;                           // 0x1c
    BluetoothConnectionManager *connectionManager;       // 0x20
    BluetoothPinCodeSheet *pinCodeSheet;                 // 0x24
    BluetoothConfirmationSheet *confirmationSheet;       // 0x28
    RequestType requestType;                             // 0x2c
    QString pinCode;                                     // 0x30
    QString error;                                       // 0x34
    bool deviceCreationStarted;                          // 0x38
    bool finished;                                       // 0x39
    bool trusted;                                        // 0x3a
    bool autoPairing;                                    // 0x3b
};

}

#endif
