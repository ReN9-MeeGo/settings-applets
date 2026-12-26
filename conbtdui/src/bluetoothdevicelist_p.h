#ifndef BLUETOOTHDEVICELIST_P_H
#define BLUETOOTHDEVICELIST_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MListItem>
#include <QModelIndex>
#include <QObject>
#include <QString>

class QGraphicsItem;
class QPointF;
class QSignalMapper;

namespace ConnUi {

class BluetoothDevice;
class BluetoothDeviceList;

class BluetoothDeviceContentItem : public MListItem    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit BluetoothDeviceContentItem(QGraphicsItem *);
    BluetoothDeviceContentItem(const QString &, QGraphicsItem *);
    virtual ~BluetoothDeviceContentItem();

public:
    void createLayout(const QString &);    // ?
    void setClassOfDevice(unsigned int);
    void setLabel(const QString &);

private:
    // members: see notes
};

class BluetoothDeviceListPrivate : public QObject    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit BluetoothDeviceListPrivate(BluetoothDeviceList *);
    virtual ~BluetoothDeviceListPrivate();

public slots:
    void deviceSelected(const QModelIndex &proxyIndex);
    void deviceLongTapped(const QModelIndex &proxyIndex, const QPointF &position);
    void setTrustedActionTriggered(int row);
    void setUntrustedActionTriggered(int row);
    void connectActionTriggered(int row);
    void disconnectActionTriggered(int row);
    void removePairingActionsTriggered(int row);
    void blockActionTriggered(int row);
    void deviceConnectionFinished();
    void connectionFailed(const QString &reason);
    void blockDevice(const BluetoothDevice &device);
    void blockDisconnectedDevice();
    void longTapTimeout();

public:
    void createAction(const QString &, QSignalMapper *, int);    // ?

private:
    // members: see notes
};

}

#endif
