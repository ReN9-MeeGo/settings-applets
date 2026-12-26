#ifndef MYDEVICESETTINGSVIEW_H
#define MYDEVICESETTINGSVIEW_H

#include <MWidget>

namespace ConnUi {

class BluetoothAdapter;

class MyDeviceSettingsViewPrivate;

class MyDeviceSettingsView : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    MyDeviceSettingsView(BluetoothAdapter &, MWidget *);
    virtual ~MyDeviceSettingsView();
    virtual void createContent();

signals:
    void mandatoryValuesProvided(bool provided);

public:
    bool save();

private:
    Q_DECLARE_PRIVATE(MyDeviceSettingsView)
    MyDeviceSettingsViewPrivate *d_ptr;    // 0x1c
};

}

#endif
