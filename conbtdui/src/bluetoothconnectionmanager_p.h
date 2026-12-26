#ifndef BLUETOOTHCONNECTIONMANAGER_P_H
#define BLUETOOTHCONNECTIONMANAGER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class QDBusPendingCallWatcher;

namespace ConnUi {

class BluetoothConnectionManager;
class BluetoothDevice;

class BluetoothConnectionManagerPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    BluetoothConnectionManagerPrivate(const BluetoothDevice &, BluetoothConnectionManager *);
    virtual ~BluetoothConnectionManagerPrivate();

public slots:
    void connectAudioCallback(QDBusPendingCallWatcher *watcher);
    void devicePropertyChanged(const QString &property);
    void deviceDisconnected();
    void disconnectFailed();
    void connectAudio();

public:
    void disconnectPreviousAndConnectAudio();    // ?
    void disconnectAnyAudio();    // ?
    void createAudioInterface();    // ?

private:
    // members: see notes
};

}

#endif
