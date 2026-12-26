#ifndef BLUETOOTHDEVICESELECTIONSHEET_H
#define BLUETOOTHDEVICESELECTIONSHEET_H

#include <QMap>
#include <QString>
#include <QVariant>
#include "simplesheet.h"

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;
class BluetoothDeviceSelectionSheetPrivate;

class BluetoothDeviceSelectionSheet : public SimpleSheet    // sizeof 0x24
{
    Q_OBJECT
    Q_PROPERTY(bool pending READ isPending WRITE setPending)

public:
    BluetoothDeviceSelectionSheet(BluetoothAdapter *adapter, QMap<QString, QVariant> filter);
    virtual ~BluetoothDeviceSelectionSheet();
    virtual void enterDisplayEvent();
    virtual void exitDisplayEvent();
    virtual void done(bool accepted);
    virtual void createContent();

signals:
    void deviceSelectionFinished(const BluetoothDevice &device);

public slots:
    void setPending(bool pending);

public:
    bool isPending() const;
    void setScanFinished(bool finished);
    bool isInSwitcher() const;

private:
    Q_DECLARE_PRIVATE(BluetoothDeviceSelectionSheet)
    BluetoothDeviceSelectionSheetPrivate *d_ptr;    // 0x20
};

}

#endif
