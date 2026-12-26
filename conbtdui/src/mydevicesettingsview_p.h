#ifndef MYDEVICESETTINGSVIEW_P_H
#define MYDEVICESETTINGSVIEW_P_H

#include <QObject>

class MTextEdit;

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

public:
    BluetoothAdapter &adapter;    // 0x8
    int unused;    // 0xc
    MTextEdit *nameEdit;    // 0x10
    MyDeviceSettingsView *view;    // 0x14
};

}

#endif
