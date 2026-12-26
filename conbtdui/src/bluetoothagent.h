#ifndef BLUETOOTHAGENT_H
#define BLUETOOTHAGENT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothDevice;

class BluetoothAgentPrivate;

class BluetoothAgent : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path)

public:
    explicit BluetoothAgent(QObject *);
    virtual ~BluetoothAgent();

signals:
    void release();
    void cancel();
    void pinCodeRequested(const BluetoothDevice &device);
    void passkeyRequested(const BluetoothDevice &device);
    void confirmationRequested(const BluetoothDevice &device, uint passkey);
    void authorizationRequested(const BluetoothDevice &device, const QString &profile);
    void modeChangeConfirmationRequested(const QString &mode);

public slots:
    void providePinCode(const BluetoothDevice &device, const QString &code);
    void providePasskey(const BluetoothDevice &device, uint passkey);
    void confirmPasskey(const BluetoothDevice &device);
    void authorizeDevice(const BluetoothDevice &device);
    void rejectDevice(const BluetoothDevice &device);
    void confirmModeChange();
    void rejectModeChange();

public:
    void agentCalled() const;    // ?
    QString path() const;

private:
    friend class BluetoothAgentPrivate;
    BluetoothAgentPrivate *d_ptr;    // 0x8
};

}

#endif
