#ifndef BLUETOOTHDEVICECONTENTITEM_H
#define BLUETOOTHDEVICECONTENTITEM_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MListItem>
#include <QString>

class QGraphicsItem;

namespace ConnUi {

class BluetoothDeviceContentItem : public MListItem    // sizeof 0x30
{
    Q_OBJECT

public:
    explicit BluetoothDeviceContentItem(QGraphicsItem *);
    BluetoothDeviceContentItem(const QString &, QGraphicsItem *);
    virtual ~BluetoothDeviceContentItem();

public:
    void createLayout(const QString &);    // ?
    void setClassOfDevice(unsigned int);
    void setLabel(const QString &);

private:
    // members: see notes
};

}

#endif
