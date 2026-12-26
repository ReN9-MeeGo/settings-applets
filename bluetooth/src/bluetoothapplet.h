#ifndef BLUETOOTHAPPLET_H
#define BLUETOOTHAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothWidget;
class DeviceListWidget;
class MyDeviceSettingsSheet;
class PairedDeviceSettingsSheet;
class SimpleSheet;

class BluetoothApplet : public QObject, public DcpAppletIf    // sizeof 0x24
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    enum Page { MainPage = 0, DeviceListPage = 2 };

    BluetoothApplet();
    virtual ~BluetoothApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

public:
    DcpWidget *mainPage();
    DcpWidget *deviceListPage();
    void launchEditor(const QString &address);
    SimpleSheet *pairedDeviceSettingsWindow();
    SimpleSheet *myDeviceSettingsWindow();

private:
    QPointer<BluetoothWidget> mainWidget;    // 0xc
    QPointer<PairedDeviceSettingsSheet> pairedDeviceSheet;    // 0x10
    QPointer<MyDeviceSettingsSheet> myDeviceSheet;    // 0x14
    QPointer<DeviceListWidget> deviceListWidget;    // 0x18
    BluetoothAdapter *adapter;    // 0x1c
    void *unused;    // 0x20, never touched
};

}

#endif
