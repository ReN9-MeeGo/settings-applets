#ifndef BLUETOOTHDEVICELIST_P_H
#define BLUETOOTHDEVICELIST_P_H

#include <MListItem>
#include <QModelIndex>
#include <QObject>
#include <QString>

class MImageWidget;
class MLabel;
class MProgressIndicator;
class QGraphicsItem;
class QGraphicsLayout;
class QGraphicsLinearLayout;
class QPointF;
class QSignalMapper;
class QTimer;

namespace ConnUi {

class BluetoothDevice;
class BluetoothDeviceList;
class BluetoothDeviceModel;
class BluetoothDeviceUiModel;

class BluetoothDeviceContentItem : public MListItem    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit BluetoothDeviceContentItem(QGraphicsItem *parent = 0);
    BluetoothDeviceContentItem(const QString &type, QGraphicsItem *parent = 0);
    virtual ~BluetoothDeviceContentItem();

public:
    QGraphicsLayout *createLayout(const QString &type);
    void setClassOfDevice(unsigned int classOfDevice);
    void setLabel(const QString &text);

private:
    QGraphicsLinearLayout *layout;    // 0x1c
    MLabel *label;                    // 0x20
    MImageWidget *icon;               // 0x24
    MImageWidget *trustedIcon;        // 0x28
    MProgressIndicator *spinner;      // 0x2c
};

class BluetoothDeviceListPrivate : public QObject    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit BluetoothDeviceListPrivate(BluetoothDeviceList *list);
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
    void createAction(const QString &text, QSignalMapper *mapper, int row);

    BluetoothDeviceList *list;            // 0x8
    BluetoothDeviceModel *deviceModel;    // 0xc
    BluetoothDeviceUiModel *uiModel;      // 0x10
    QString addressToBlock;               // 0x14
    BluetoothDevice *deviceToBlock;       // 0x18
    BluetoothDevice *selectedDevice;      // 0x1c
    QSignalMapper *trustMapper;           // 0x20
    QSignalMapper *untrustMapper;         // 0x24
    QSignalMapper *connectMapper;         // 0x28
    QSignalMapper *disconnectMapper;      // 0x2c
    QSignalMapper *removeMapper;          // 0x30
    QSignalMapper *blockMapper;           // 0x34
    QTimer *longTapTimer;                 // 0x38
    int selectedRow;                      // 0x3c
    bool immediateSelection;              // 0x40
};

}

#endif
