#ifndef BLUETOOTHADAPTER_P_H
#define BLUETOOTHADAPTER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QVariant>

class QDBusObjectPath;
class QDBusPendingCallWatcher;
class QDBusVariant;
class QVariantMap;

namespace ConnUi {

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
    void disconnectAndPowerOff();    // ?
    void powerOff();    // ?
    void deviceForAddress(const QString &) const;    // ?
    void setProperty(const QString &, const QVariant &);
    void disconnectAll();    // ?
    void listDevices() const;    // ?
    void getProperties();    // ?
    void savedDiscoverableStatus() const;    // ?
    void setSavedDiscoverableStatus(bool);
    void isValid() const;    // ?

private:
    // members: see notes
};

}

#endif
