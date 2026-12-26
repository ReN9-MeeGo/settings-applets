#ifndef BLUETOOTHSETTINGSVIEW_H
#define BLUETOOTHSETTINGSVIEW_H

#include <MWidget>
#include "bluetoothdevice.h"

class QGraphicsItem;

namespace ConnUi {

class BluetoothAdapter;

class BluetoothSettingsViewPrivate;

class BluetoothSettingsView : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    BluetoothSettingsView(BluetoothAdapter *adapter, QGraphicsItem *parent = 0);
    virtual ~BluetoothSettingsView();
    virtual void enterDisplayEvent();
    virtual void initWidget();

signals:
    void pairedDeviceSelected(BluetoothDevice device);
    void myDeviceSelected();
    void deviceListSelected();

private:
    Q_DECLARE_PRIVATE(BluetoothSettingsView)
    BluetoothSettingsViewPrivate *d_ptr;    // 0x1c
};

}

#endif
