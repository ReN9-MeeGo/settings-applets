#ifndef BLUETOOTHCONNECTIONMANAGER_H
#define BLUETOOTHCONNECTIONMANAGER_H

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothDevice;

class BluetoothConnectionManagerPrivate;

class BluetoothConnectionManager : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    BluetoothConnectionManager(const BluetoothDevice &device, QObject *parent = 0);
    virtual ~BluetoothConnectionManager();

signals:
    void connected();
    void connectionFailed(QString reason);
    void disconnected();
    void disconnectionFailed(QString reason);

public slots:
    void connect();
    void disconnect();

public:
    bool isAudioConnected();
    bool isConnectable() const;
    static bool isConnectable(const BluetoothDevice &device);
    bool shouldAutoConnect() const;
    const BluetoothDevice &device() const;

private:
    Q_DECLARE_PRIVATE(BluetoothConnectionManager)
    BluetoothConnectionManagerPrivate *d_ptr;    // 0x8
};

}

#endif
