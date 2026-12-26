#ifndef DEVICELISTWIDGET_H
#define DEVICELISTWIDGET_H

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothApplet;
class BluetoothDevice;
class BluetoothDeviceList;
class BluetoothDeviceModel;
class BluetoothPairingProcess;

class DeviceListWidget : public DcpWidget    // sizeof 0x3c
{
    Q_OBJECT

public:
    DeviceListWidget(BluetoothApplet *applet, BluetoothAdapter *adapter, QGraphicsWidget *parent = 0);
    virtual ~DeviceListWidget();
    virtual void enterDisplayEvent();
    virtual void exitDisplayEvent();
    virtual bool back();
    virtual QString title() const;

private slots:
    void deviceSelectedFromList(const BluetoothDevice &device);
    void pairingStarted();
    void updateDiscovery();
    void connectingStarted();
    void connectingStopped();
    void adapterPropertyChanged(const QString &property);
    void adapterDisappeared();
    void adapterAppeared();
    void nfcPairingStarted();
    void nfcPairingFinished();

public:
    void initWidget();
    BluetoothDevice selectedDevice() const;

private:
    BluetoothApplet *applet;    // 0x20
    BluetoothAdapter *adapter;    // 0x24
    BluetoothDevice *device;    // 0x28
    BluetoothDeviceModel *model;    // 0x2c
    BluetoothDeviceList *list;    // 0x30
    BluetoothPairingProcess *pairingProcess;    // 0x34
    bool connecting;    // 0x38
    bool discovering;    // 0x39
    bool nfcPairing;    // 0x3a
};

}

#endif
