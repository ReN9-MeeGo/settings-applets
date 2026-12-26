#ifndef BLUETOOTHADAPTER_H
#define BLUETOOTHADAPTER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "bluetoothdevice.h"
#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAgent;
class BluetoothDevice;

class BluetoothAdapterPrivate;

class BluetoothAdapter : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool discoverable READ isDiscoverable WRITE setDiscoverable)
    Q_PROPERTY(bool powered READ isPowered WRITE setPowered)
    Q_PROPERTY(bool discovering READ isDiscovering)
    Q_PROPERTY(QString address READ address)
    Q_PROPERTY(QString name READ name WRITE setName)
    Q_PROPERTY(bool discoverableSync READ isDiscoverableSync WRITE setDiscoverableSync)

public:
    explicit BluetoothAdapter(QObject *);
    virtual ~BluetoothAdapter();

signals:
    void propertyChanged(const QString &property);
    void deviceDiscovered(BluetoothDevice);
    void deviceCreated(const BluetoothDevice &);
    void deviceRemoved(const BluetoothDevice &);
    void deviceCreationFailed(const QString &);
    void adapterInvalid();
    void adapterValid();
    void sessionObtained();
    void sessionRejected();

public slots:
    void startCreatingPairedDevice(const BluetoothDevice &device, const BluetoothAgent *agent);
    void startCreatingDevice(const BluetoothDevice &device);
    void cancelDeviceCreation(const BluetoothDevice &device);
    void removeDevice(const BluetoothDevice &device);
    void startDiscovery();
    void stopDiscovery();

public:
    void setPowered(bool);
    BluetoothDevice deviceForAddress(const QString &) const;
    bool isDiscoverable() const;
    void setDiscoverable(bool);
    bool isPowered() const;
    bool isDiscovering() const;
    QString address() const;
    QString name() const;
    void classOfDevice() const;    // ?
    void restoreVisibility();    // ?
    void setName(const QString &);
    static BluetoothAdapter *defaultAdapter();
    void listDevices() const;    // ?
    void unregisterAgent(const BluetoothAgent &);    // ?
    void releaseSession();    // ?
    void registerAgent(const BluetoothAgent &);    // ?
    void requestSession();    // ?
    bool isValid() const;
    void setDiscoverableSync(bool);
    bool isDiscoverableSync() const;

private:
    Q_DECLARE_PRIVATE(BluetoothAdapter)
    BluetoothAdapterPrivate *d_ptr;
};

}

#endif
