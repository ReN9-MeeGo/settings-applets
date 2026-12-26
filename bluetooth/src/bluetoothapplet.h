#ifndef BLUETOOTHAPPLET_H
#define BLUETOOTHAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

namespace ConnUi {

class BluetoothApplet : public QObject, public DcpAppletIf    // sizeof 0x24
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    BluetoothApplet();
    virtual ~BluetoothApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

public:
    void mainPage();    // ?
    void deviceListPage();    // ?
    void launchEditor(const QString &);    // ?
    void pairedDeviceSettingsWindow();    // ?
    void myDeviceSettingsWindow();    // ?

private:
    // members: see notes
};

}

#endif
