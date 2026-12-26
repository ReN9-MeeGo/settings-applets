#ifndef BLUETOOTHCONNECTIONMANAGER_H
#define BLUETOOTHCONNECTIONMANAGER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothDevice;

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
    void isConnectable() const;    // ?
    void isConnectable(const BluetoothDevice &);    // ?
    void shouldAutoConnect() const;    // ?
    void device() const;    // ?

private:
    // members: see notes
};

}

#endif
