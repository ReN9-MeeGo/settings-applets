#ifndef MYDEVICESETTINGSVIEW_H
#define MYDEVICESETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

namespace ConnUi {

class BluetoothAdapter;

class MyDeviceSettingsViewPrivate;

class MyDeviceSettingsView : public MWidget
{
    Q_OBJECT

public:
    MyDeviceSettingsView(BluetoothAdapter &, MWidget *);
    virtual ~MyDeviceSettingsView();
    virtual void createContent();    // ?

signals:
    void mandatoryValuesProvided(bool provided);

public:
    bool save();

private:
    MyDeviceSettingsViewPrivate *d_ptr;
};

}

#endif
