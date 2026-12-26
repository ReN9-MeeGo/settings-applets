#ifndef BLUETOOTHDEVICESELECTIONSHEET_P_H
#define BLUETOOTHDEVICESELECTIONSHEET_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;
class BluetoothDeviceSelectionSheet;

class BluetoothDeviceSelectionSheetPrivate : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    BluetoothDeviceSelectionSheetPrivate(BluetoothDeviceSelectionSheet *, BluetoothAdapter *);
    virtual ~BluetoothDeviceSelectionSheetPrivate();

public slots:
    void deviceSelectedFromList(const BluetoothDevice &device);
    void adapterPropertyChanged(const QString &property);
    void updateDiscovery();
    void sheetAppeared();

private:
    // members: see notes
};

}

#endif
