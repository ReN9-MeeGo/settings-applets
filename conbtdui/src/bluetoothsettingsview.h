#ifndef BLUETOOTHSETTINGSVIEW_H
#define BLUETOOTHSETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>
#include "bluetoothdevice.h"

class QGraphicsItem;

namespace ConnUi {

class BluetoothAdapter;

class BluetoothSettingsViewPrivate;

class BluetoothSettingsView : public MWidget
{
    Q_OBJECT

public:
    BluetoothSettingsView(BluetoothAdapter *adapter, QGraphicsItem *parent = 0);
    virtual ~BluetoothSettingsView();
    virtual void enterDisplayEvent();
    virtual void initWidget();    // ?

signals:
    void pairedDeviceSelected(BluetoothDevice device);
    void myDeviceSelected();
    void deviceListSelected();

private:
    Q_DECLARE_PRIVATE(BluetoothSettingsView)
    BluetoothSettingsViewPrivate *d_ptr;
};

}

#endif
