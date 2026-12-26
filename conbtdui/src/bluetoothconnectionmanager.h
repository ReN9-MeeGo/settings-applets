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
    BluetoothConnectionManager(const BluetoothDevice &, QObject *);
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
    void isAudioConnected();    // ?
    bool isConnectable() const;
    void isConnectable(const BluetoothDevice &);    // ?
    bool shouldAutoConnect() const;
    void device() const;    // ?

private:
    Q_DECLARE_PRIVATE(BluetoothConnectionManager)
    BluetoothConnectionManagerPrivate *d_ptr;    // 0x8
};

}

#endif
