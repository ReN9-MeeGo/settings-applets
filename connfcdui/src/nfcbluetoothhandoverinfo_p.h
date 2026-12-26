#ifndef NFCBLUETOOTHHANDOVERINFO_P_H
#define NFCBLUETOOTHHANDOVERINFO_P_H

#include <QDBusObjectPath>
#include <QEventLoop>
#include <QObject>
#include <QString>
#include <QVariant>

class QDBusArgument;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;

struct BluetoothHandoverData
{
    QDBusObjectPath path;    // 0x0
    QString address;         // 0x4
};

class NfcBluetoothHandoverInfoPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit NfcBluetoothHandoverInfoPrivate(const QVariant &);
    virtual ~NfcBluetoothHandoverInfoPrivate();

public slots:
    bool startCreatingDevice();
    void deviceCreated(const BluetoothDevice &newDevice);
    void deviceCreationFailed(const QString &reason);

public:
    bool creating;                     // 0x8
    QEventLoop eventLoop;              // 0xc
    QVariant data;                     // 0x18
    BluetoothHandoverData handover;    // 0x28
    BluetoothDevice *device;           // 0x30
    BluetoothAdapter *adapter;         // 0x34
};

}

QDBusArgument &operator<<(QDBusArgument &argument, const ConnUi::BluetoothHandoverData &data);
const QDBusArgument &operator>>(const QDBusArgument &argument, ConnUi::BluetoothHandoverData &data);

#endif
