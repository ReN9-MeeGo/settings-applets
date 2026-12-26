#ifndef BLUETOOTHAGENT_H
#define BLUETOOTHAGENT_H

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
    explicit BluetoothAgent(QObject *parent = 0);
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
    bool agentCalled() const;
    QString path() const;

private:
    Q_DECLARE_PRIVATE(BluetoothAgent)
    BluetoothAgentPrivate *d_ptr;    // 0x8
};

}

#endif
