#ifndef BLUETOOTHDEVICE_P_H
#define BLUETOOTHDEVICE_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QMap>
#include <QObject>
#include <QString>
#include <QVariant>

class QDBusObjectPath;
class QDBusVariant;

namespace ConnUi {

class BluetoothDevice;

class BluetoothDevicePrivate : public QObject    // sizeof 0x18
{
    Q_OBJECT

public:
    BluetoothDevicePrivate();
    BluetoothDevicePrivate(QMap<QString, QVariant> const &);
    explicit BluetoothDevicePrivate(const QDBusObjectPath &);
    virtual ~BluetoothDevicePrivate();

public slots:
    void propertyChanged(const QString &property, const QDBusVariant &value);

public:
    void getProperties();    // ?
    void setRssi(const QString &, int);
    void resolveAddress() const;    // ?
    void removeParent(BluetoothDevice *);    // ?
    void setProperty(const QString &, const QVariant &);
    void addParent(BluetoothDevice *);    // ?
    void rssi(const QString &);    // ?

private:
    // members: see notes
};

}

#endif
