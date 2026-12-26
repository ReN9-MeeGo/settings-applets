#ifndef BLUETOOTHDEVICESELECTIONSHEET_H
#define BLUETOOTHDEVICESELECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QMap>
#include <QString>
#include <QVariant>
#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;

class BluetoothDeviceSelectionSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT
    Q_PROPERTY(bool pending READ pending WRITE setPending)

public:
    BluetoothDeviceSelectionSheet(BluetoothAdapter *, QMap<QString, QVariant>);
    virtual ~BluetoothDeviceSelectionSheet();
    virtual void enterDisplayEvent();    // ?
    virtual void exitDisplayEvent();    // ?
    virtual void done(bool);    // ?
    virtual void createContent();    // ?

signals:
    void deviceSelectionFinished(const BluetoothDevice &);

public slots:
    void setPending(bool pending);

public:
    void isPending() const;    // ?
    void setScanFinished(bool);
    void isInSwitcher() const;    // ?

private:
    // members: see notes
};

}

#endif
