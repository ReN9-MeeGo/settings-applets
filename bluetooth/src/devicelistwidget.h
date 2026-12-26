#ifndef DEVICELISTWIDGET_H
#define DEVICELISTWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothApplet;
class BluetoothDevice;

class DeviceListWidget : public DcpWidget    // sizeof 0x3c
{
    Q_OBJECT

public:
    DeviceListWidget(BluetoothApplet *, BluetoothAdapter *, QGraphicsWidget *);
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
    void initWidget();    // ?
    void selectedDevice() const;    // ?

private:
    // members: see notes
};

}

#endif
