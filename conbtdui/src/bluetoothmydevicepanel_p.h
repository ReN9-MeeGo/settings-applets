#ifndef BLUETOOTHMYDEVICEPANEL_P_H
#define BLUETOOTHMYDEVICEPANEL_P_H

#include <QObject>
#include <QString>

class MButton;

namespace ConnUi {

class BluetoothAdapter;
class DrillDownItem;
class SimpleCheckBoxLabel;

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
    void updateName();
    void updateDiscoverable();

    BluetoothAdapter *adapter;    // 0x8
    DrillDownItem *nameItem;    // 0xc
    MButton *discoverableButton;    // 0x10
    SimpleCheckBoxLabel *discoverableLabel;    // 0x14
};

}

#endif
