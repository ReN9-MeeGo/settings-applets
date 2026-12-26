#ifndef PAIREDDEVICESETTINGSVIEW_P_H
#define PAIREDDEVICESETTINGSVIEW_P_H

#include <QObject>
#include <QString>
#include "bluetoothdevice.h"

class MButton;
class MLabel;
class MTextEdit;
class QGraphicsLinearLayout;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothConnectionManager;
class BluetoothTrustPanel;
class PairedDeviceSettingsView;

class PairedDeviceSettingsViewPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    PairedDeviceSettingsViewPrivate(const BluetoothDevice &device, BluetoothAdapter *adapter,
                                    PairedDeviceSettingsView *view);
    virtual ~PairedDeviceSettingsViewPrivate();

public slots:
    void removePairing();
    void connectDisconnect();
    void devicePropertyChanged(const QString &property);
    void adapterPropertyChanged(const QString &property);
    void connectionFailed(QString reason);
    void nameFieldChanged();

public:
    void updateConnectButton();
    void updateProfiles();
    QString deviceDisplayName() const;
    void updateTrustedSwitch();

public:
    BluetoothDevice device;                            // 0x8
    BluetoothAdapter *adapter;                         // 0x14
    PairedDeviceSettingsView *view;                    // 0x18
    MTextEdit *nameEdit;                               // 0x1c
    BluetoothTrustPanel *trustPanel;                   // 0x20
    MLabel *profilesLabel;                             // 0x24
    MButton *connectButton;                            // 0x28
    MButton *removeButton;                             // 0x2c
    BluetoothConnectionManager *connectionManager;     // 0x30
    QGraphicsLinearLayout *buttonLayout;               // 0x34
};

}

#endif
