#ifndef BLUETOOTHADAPTER_P_H
#define BLUETOOTHADAPTER_P_H

#include "bluetoothadapter.h"
#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>

class QDBusInterface;
class QDBusObjectPath;
class QDBusPendingCallWatcher;
class QDBusServiceWatcher;
class QDBusVariant;
class QTimer;

namespace ConnUi {

class RadioState;

// One object for all BluetoothAdapter instances of the process
class BluetoothAdapterPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    BluetoothAdapterPrivate();
    virtual ~BluetoothAdapterPrivate();

signals:
    void discoverableStateInconsistent();

public slots:
    void propertyChanged(const QString &property, const QDBusVariant &value);
    void deviceFound(const QString &address, const QVariantMap &value);
    void deviceCreated(const QDBusObjectPath &path);
    void deviceRemoved(const QDBusObjectPath &path);
    void deviceCreationFinished(QDBusPendingCallWatcher *watcher);
    void sessionRequestReply(QDBusPendingCallWatcher *watcher);
    void serviceRegistered();
    void serviceUnregistered();
    void getBluezAdapter();
    void restoreVisibility();
    void deviceDisconnected(const QString &property);

public:
    void disconnectAndPowerOff();
    void powerOff();
    BluetoothDevice deviceForAddress(const QString &address) const;
    void setProperty(const QString &name, const QVariant &value);
    void disconnectAll();
    QList<BluetoothDevice> listDevices() const;
    void getProperties();
    bool savedDiscoverableStatus() const;
    void setSavedDiscoverableStatus(bool discoverable);
    bool isValid() const;

    static BluetoothAdapterPrivate *globalInstance;
    static int refCount;

    bool unused;                             // 0x8, only set to false
    bool propertiesValid;                    // 0x9
    QVariantMap properties;                  // 0xc
    QDBusInterface *interface;               // 0x10
    RadioState *radioState;                  // 0x14
    QDBusServiceWatcher *serviceWatcher;     // 0x18
    bool serviceAvailable;                   // 0x1c
    QTimer *timer;                           // 0x20
    int retryCount;                          // 0x24
    bool poweredOn;                          // 0x28
    QList<BluetoothDevice *> devices;        // 0x2c
    bool discoverableSync;                   // 0x30
    QList<BluetoothAdapter *> adapters;      // 0x34
};

}

#endif
