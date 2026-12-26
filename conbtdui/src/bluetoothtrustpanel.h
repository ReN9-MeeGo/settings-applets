#ifndef BLUETOOTHTRUSTPANEL_H
#define BLUETOOTHTRUSTPANEL_H

#include <MWidgetController>
#include <QObject>

class QEvent;
class QGraphicsItem;

namespace ConnUi {

class BluetoothTrustPanelPrivate;

class BluetoothTrustPanel : public MWidgetController    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool trusted READ isTrusted WRITE setTrusted)

public:
    explicit BluetoothTrustPanel(QGraphicsItem *parent = 0);
    BluetoothTrustPanel(bool trusted, QGraphicsItem *parent = 0);
    virtual ~BluetoothTrustPanel();
    virtual bool eventFilter(QObject *, QEvent *);

signals:
    void valueChanged();

public:
    void initPanel();
    bool isTrusted() const;
    void setTrusted(bool);
    void setEnabled(bool);

private:
    Q_DECLARE_PRIVATE(BluetoothTrustPanel)
    BluetoothTrustPanelPrivate *d_ptr;    // 0x1c
};

}

#endif
