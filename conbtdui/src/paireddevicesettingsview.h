#ifndef PAIREDDEVICESETTINGSVIEW_H
#define PAIREDDEVICESETTINGSVIEW_H

#include <MWidget>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;

class PairedDeviceSettingsViewPrivate;

class PairedDeviceSettingsView : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    PairedDeviceSettingsView(BluetoothDevice &device, BluetoothAdapter *adapter, MWidget *parent = 0);
    virtual ~PairedDeviceSettingsView();
    virtual void createContent();

signals:
    void pairingRemoved();
    void mandatoryValuesProvided(bool provided);

public:
    bool save() const;

private:
    Q_DECLARE_PRIVATE(PairedDeviceSettingsView)
    PairedDeviceSettingsViewPrivate *d_ptr;    // 0x1c
};

}

#endif
