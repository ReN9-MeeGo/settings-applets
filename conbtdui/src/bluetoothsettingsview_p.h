#ifndef BLUETOOTHSETTINGSVIEW_P_H
#define BLUETOOTHSETTINGSVIEW_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAdapter;
class BluetoothSettingsView;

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
    void updatePoweredStatus();    // ?

private:
    // members: see notes
};

}

#endif
