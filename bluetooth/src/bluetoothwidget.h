#ifndef BLUETOOTHWIDGET_H
#define BLUETOOTHWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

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
    BluetoothWidget(BluetoothApplet *, BluetoothAdapter *, QGraphicsWidget *);
    virtual ~BluetoothWidget();
    virtual QString title() const;

private slots:
    void showMyDeviceSettingsPage();
    void showDeviceListPage();

public:
    void initWidget(BluetoothAdapter *);    // ?

private:
    // members: see notes
};

}

#endif
