#ifndef BLUETOOTHDEVICE_H
#define BLUETOOTHDEVICE_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QMap>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>

class QDBusObjectPath;

namespace ConnUi {

class BluetoothDevice : public QObject    // sizeof 0xc/0x10/0x14
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName)
    Q_PROPERTY(QString address READ address)
    Q_PROPERTY(bool paired READ paired)
    Q_PROPERTY(bool trusted READ trusted WRITE setTrusted)
    Q_PROPERTY(bool connected READ connected)
    Q_PROPERTY(bool legacyPairing READ legacyPairing)
    Q_PROPERTY(MajorClass majorClass READ majorClass)
    Q_PROPERTY(ServiceClass serviceClass READ serviceClass)
    Q_PROPERTY(QStringList uuids READ uuids)
    Q_PROPERTY(int rssi READ rssi)
    Q_PROPERTY(bool blocked READ blocked)
    // moc: enum MajorClass { Miscellaneous = 0, Computer = 1, Phone = 2, LANAccessPoint = 3, AudioVideo = 4, Peripheral = 5, Imaging = 6, Wearable = 7, Toy = 8, Uncategorized = 9 }
    // moc: enum ServiceClass { Positioning = 1, Networking = 2, Rendering = 4, Capturing = 8, ObjectTransfer = 16, Audio = 32, Telephony = 64, Information = 128, AllServiceClasses = 65535 }

public:
    enum MajorClass { MajorClass_0 };    // values unknown

public:
    explicit BluetoothDevice(const BluetoothDevice &);
    BluetoothDevice();
    BluetoothDevice(const QDBusObjectPath &, QObject *);
    BluetoothDevice(QMap<QString, QVariant> const &, QObject *);
    virtual ~BluetoothDevice();

signals:
    void propertyChanged(const QString &property);

public:
    QString name() const;
    int rssi() const;
    QString address() const;
    void isPaired() const;    // ?
    void isTrusted() const;    // ?
    void isConnected() const;    // ?
    void isLegacyPairing() const;    // ?
    MajorClass majorClass() const;
    void classOfDevice() const;    // ?
    ServiceClass serviceClass() const;
    QStringList uuids() const;
    void isBlocked() const;    // ?
    void operator==(const BluetoothDevice &) const;    // ?
    void operator=(const BluetoothDevice &);    // ?
    void setName(QString);
    void setTrusted(bool);
    void setBlocked(bool);
    void disconnect();    // ?
    void path() const;    // ?
    void isValid() const;    // ?

private:
    // members: see notes
};

}

#endif
