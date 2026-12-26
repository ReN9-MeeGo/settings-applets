#ifndef BLUETOOTHSETTINGSVIEW_H
#define BLUETOOTHSETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>
#include "bluetoothdevice.h"

class QGraphicsItem;

namespace ConnUi {

class BluetoothAdapter;

class BluetoothSettingsView : public MWidget
{
    Q_OBJECT

public:
    BluetoothSettingsView(BluetoothAdapter *, QGraphicsItem *);
    virtual ~BluetoothSettingsView();
    virtual void enterDisplayEvent();
    virtual void initWidget();    // ?

signals:
    void pairedDeviceSelected(BluetoothDevice device);
    void myDeviceSelected();
    void deviceListSelected();

private:
    // members: see notes
};

}

#endif
