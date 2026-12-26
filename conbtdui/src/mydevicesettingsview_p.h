#ifndef MYDEVICESETTINGSVIEW_P_H
#define MYDEVICESETTINGSVIEW_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class BluetoothAdapter;
class MyDeviceSettingsView;

class MyDeviceSettingsViewPrivate : public QObject    // sizeof 0x18
{
    Q_OBJECT

public:
    MyDeviceSettingsViewPrivate(BluetoothAdapter &, MyDeviceSettingsView *);
    virtual ~MyDeviceSettingsViewPrivate();

public slots:
    void nameEditChanged();

private:
    // members: see notes
};

}

#endif
