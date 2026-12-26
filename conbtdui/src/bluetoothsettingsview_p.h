#ifndef BLUETOOTHSETTINGSVIEW_P_H
#define BLUETOOTHSETTINGSVIEW_P_H

#include <QObject>
#include <QString>
#include "offlinemode.h"

class MButton;
class MLinearLayoutPolicy;
class MProgressIndicator;
class QTimer;

namespace ConnUi {

class BluetoothAdapter;
class BluetoothSettingsView;
class DrillDownItem;
class SwitchBluetoothOnConfirmation;

class BluetoothSettingsViewPrivate : public QObject    // sizeof 0x40
{
    Q_OBJECT

public:
    BluetoothSettingsViewPrivate(BluetoothAdapter *, BluetoothSettingsView *);
    virtual ~BluetoothSettingsViewPrivate();

public slots:
    void adapterPropertyChanged(const QString &property);
    void onOffToggled(bool checked);
    void statusTimeout();
    void powerSettingTimeout();
    void offlineQueryfinished(int result);
    void showBluetoothToggled(bool checked);
    void updateBluetoothDevicesItem();

public:
    void updatePoweredStatus();

    Q_DECLARE_PUBLIC(BluetoothSettingsView)

    bool powered;    // 0x8
    BluetoothSettingsView *q_ptr;    // 0xc
    BluetoothAdapter *adapter;    // 0x10
    MButton *powerButton;    // 0x14
    QTimer *statusTimer;    // 0x18
    QTimer *powerTimer;    // 0x1c
    OfflineMode offlineMode;    // 0x20
    SwitchBluetoothOnConfirmation *confirmation;    // 0x2c
    MProgressIndicator *spinner;    // 0x30
    bool spinnerUsed;    // 0x34
    MLinearLayoutPolicy *powerPolicy;    // 0x38
    DrillDownItem *devicesItem;    // 0x3c
};

}

#endif
