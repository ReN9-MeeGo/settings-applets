#ifndef BLUETOOTHMYDEVICEPANEL_P_H
#define BLUETOOTHMYDEVICEPANEL_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothAdapter;

class BluetoothMyDevicePanelPrivate : public QObject    // sizeof 0x18
{
    Q_OBJECT

public:
    explicit BluetoothMyDevicePanelPrivate(BluetoothAdapter *);
    virtual ~BluetoothMyDevicePanelPrivate();

public slots:
    void discoverableToggled();
    void adapterPropertyChanged(const QString &property);

public:
    void updateName();    // ?
    void updateDiscoverable();    // ?

private:
    // members: see notes
};

}

#endif
