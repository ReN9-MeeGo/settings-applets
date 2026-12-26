#ifndef PAIREDDEVICESETTINGSVIEW_P_H
#define PAIREDDEVICESETTINGSVIEW_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothDevice;
class PairedDeviceSettingsView;

class PairedDeviceSettingsViewPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    PairedDeviceSettingsViewPrivate(const BluetoothDevice &, BluetoothAdapter *, PairedDeviceSettingsView *);
    virtual ~PairedDeviceSettingsViewPrivate();

public slots:
    void removePairing();
    void connectDisconnect();
    void devicePropertyChanged(const QString &property);
    void adapterPropertyChanged(const QString &property);
    void connectionFailed(QString reason);
    void nameFieldChanged();

public:
    void updateConnectButton();    // ?
    void updateProfiles();    // ?
    void deviceDisplayName() const;    // ?
    void updateTrustedSwitch();    // ?

private:
    // members: see notes
};

}

#endif
