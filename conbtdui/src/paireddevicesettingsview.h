#ifndef PAIREDDEVICESETTINGSVIEW_H
#define PAIREDDEVICESETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;

class PairedDeviceSettingsViewPrivate;

class PairedDeviceSettingsView : public MWidget
{
    Q_OBJECT

public:
    PairedDeviceSettingsView(BluetoothDevice &, BluetoothAdapter *, MWidget *);
    virtual ~PairedDeviceSettingsView();
    virtual void createContent();    // ?

signals:
    void pairingRemoved();
    void mandatoryValuesProvided(bool provided);

public:
    bool save() const;

private:
    Q_DECLARE_PRIVATE(PairedDeviceSettingsView)
    PairedDeviceSettingsViewPrivate *d_ptr;
};

}

#endif
