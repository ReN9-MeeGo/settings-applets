#ifndef BLUETOOTHDEVICE_H
#define BLUETOOTHDEVICE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusObjectPath>
#include <QMap>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>

class QDBusObjectPath;

namespace ConnUi {

class BluetoothDevicePrivate;

class BluetoothDevice : public QObject    // sizeof 0xc/0x10/0x14
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName)
    Q_PROPERTY(QString address READ address)
    Q_PROPERTY(bool paired READ isPaired)
    Q_PROPERTY(bool trusted READ isTrusted WRITE setTrusted)
    Q_PROPERTY(bool connected READ isConnected)
    Q_PROPERTY(bool legacyPairing READ isLegacyPairing)
    Q_PROPERTY(MajorClass majorClass READ majorClass)
    Q_PROPERTY(ServiceClass serviceClass READ serviceClass)
    Q_PROPERTY(QStringList uuids READ uuids)
    Q_PROPERTY(int rssi READ rssi)
    Q_PROPERTY(bool blocked READ isBlocked)
    Q_ENUMS(MajorClass)
    Q_ENUMS(ServiceClass)

public:
    enum MajorClass { Miscellaneous = 0, Computer = 1, Phone = 2, LANAccessPoint = 3, AudioVideo = 4, Peripheral = 5, Imaging = 6, Wearable = 7, Toy = 8, Uncategorized = 9 };
    enum ServiceClass { Positioning = 1, Networking = 2, Rendering = 4, Capturing = 8, ObjectTransfer = 16, Audio = 32, Telephony = 64, Information = 128, AllServiceClasses = 65535 };

public:
    BluetoothDevice(const BluetoothDevice &);
    BluetoothDevice();
    BluetoothDevice(const QDBusObjectPath &path, QObject *parent = 0);
    BluetoothDevice(const QVariantMap &properties, QObject *parent = 0);
    virtual ~BluetoothDevice();

signals:
    void propertyChanged(const QString &property);

public:
    QString name() const;
    int rssi() const;
    QString address() const;
    bool isPaired() const;
    bool isTrusted() const;
    bool isConnected() const;
    bool isLegacyPairing() const;
    MajorClass majorClass() const;
    void classOfDevice() const;    // ?
    ServiceClass serviceClass() const;
    QStringList uuids() const;
    bool isBlocked() const;
    bool operator==(const BluetoothDevice &) const;
    BluetoothDevice &operator=(const BluetoothDevice &);
    void setName(QString);
    void setTrusted(bool);
    void setBlocked(bool);
    void disconnect();    // ?
    void path() const;    // ?
    bool isValid() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDevice)
    BluetoothDevicePrivate *d_ptr;    // 0x8
};

}

#endif
