#ifndef BLUETOOTHTRUSTPANEL_H
#define BLUETOOTHTRUSTPANEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QObject>

class QEvent;
class QGraphicsItem;

namespace ConnUi {

class BluetoothTrustPanel : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool trusted READ trusted WRITE setTrusted)

public:
    explicit BluetoothTrustPanel(QGraphicsItem *);
    BluetoothTrustPanel(bool, QGraphicsItem *);
    virtual ~BluetoothTrustPanel();
    virtual bool eventFilter(QObject *, QEvent *);

signals:
    void valueChanged();

public:
    void initPanel();    // ?
    void isTrusted() const;    // ?
    void setTrusted(bool);
    void setEnabled(bool);

private:
    // members: see notes
};

}

#endif
