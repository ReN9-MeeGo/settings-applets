#ifndef BLUETOOTHWIDGET_H
#define BLUETOOTHWIDGET_H

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothApplet;

class BluetoothWidget : public DcpWidget    // sizeof 0x24
{
    Q_OBJECT

public:
    BluetoothWidget(BluetoothApplet *applet, BluetoothAdapter *adapter, QGraphicsWidget *parent = 0);
    virtual ~BluetoothWidget();
    virtual QString title() const;

private slots:
    void showMyDeviceSettingsPage();
    void showDeviceListPage();

public:
    void initWidget(BluetoothAdapter *adapter);

private:
    BluetoothApplet *applet;    // 0x20
};

}

#endif
