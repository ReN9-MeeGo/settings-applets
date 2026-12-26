#ifndef BLUETOOTHCONNECTIONMANAGER_P_H
#define BLUETOOTHCONNECTIONMANAGER_P_H

#include <QObject>
#include <QSet>
#include <QString>

#include "bluetoothdevice.h"

class QDBusInterface;
class QDBusPendingCallWatcher;

namespace ConnUi {

class BluetoothConnectionManager;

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
    void disconnectPreviousAndConnectAudio();
    bool disconnectAnyAudio();
    QDBusInterface *createAudioInterface();

    static QSet<QString> audioProfiles;

    BluetoothDevice device;                 // 0x8
    QDBusInterface *audioInterface;         // 0x14
    bool connecting;                        // 0x18
    BluetoothConnectionManager *manager;    // 0x1c
};

}

#endif
