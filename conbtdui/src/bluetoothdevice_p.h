#ifndef BLUETOOTHDEVICE_P_H
#define BLUETOOTHDEVICE_P_H

#include <QHash>
#include <QMap>
#include <QObject>
#include <QSet>
#include <QString>
#include <QVariant>

class QDBusInterface;
class QDBusObjectPath;
class QDBusVariant;

namespace ConnUi {

class BluetoothDevice;

class BluetoothDevicePrivate : public QObject    // sizeof 0x18
{
    Q_OBJECT

public:
    BluetoothDevicePrivate();
    explicit BluetoothDevicePrivate(const QVariantMap &properties);
    explicit BluetoothDevicePrivate(const QDBusObjectPath &);
    virtual ~BluetoothDevicePrivate();

public slots:
    void propertyChanged(const QString &property, const QDBusVariant &value);

public:
    void getProperties();
    static void setRssi(const QString &address, int rssi);
    QString resolveAddress() const;
    void removeParent(BluetoothDevice *parent);
    void setProperty(const QString &, const QVariant &);
    void addParent(BluetoothDevice *parent);
    static int rssi(const QString &address);

    static QHash<QString, int> rssiTable;
    static int deviceCount;

    bool propertiesValid;    // 0x8
    QVariantMap properties;    // 0xc
    QDBusInterface *interface;    // 0x10
    QSet<BluetoothDevice *> parents;    // 0x14
};

}

#endif
