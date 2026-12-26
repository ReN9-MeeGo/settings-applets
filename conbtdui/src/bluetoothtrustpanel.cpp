#include "bluetoothtrustpanel.h"
#include "simpleinformationbanner.h"
#include <MButton>
#include <MLabel>
#include <QEvent>
#include <QGraphicsLinearLayout>

namespace ConnUi {

struct BluetoothTrustPanelPrivate
{
    BluetoothTrustPanelPrivate() : button(0) {}

    MButton *button;
};

BluetoothTrustPanel::BluetoothTrustPanel(bool trusted, QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new BluetoothTrustPanelPrivate)
{
    initPanel();
    d_ptr->button->setChecked(trusted);
    connect(d_ptr->button, SIGNAL(toggled(bool)), this, SIGNAL(valueChanged()));
}

BluetoothTrustPanel::BluetoothTrustPanel(QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new BluetoothTrustPanelPrivate)
{
    initPanel();
    connect(d_ptr->button, SIGNAL(toggled(bool)), this, SIGNAL(valueChanged()));
}

void BluetoothTrustPanel::initPanel()
{
    setStyleName("CommonPanel");
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    MLabel *label = new MLabel(qtTrId("qtn_conn_bt_authorization"));
    label->setStyleName("CommonSingleTitle");
    layout->addItem(label);
    layout->setAlignment(label, Qt::AlignLeft | Qt::AlignVCenter);

    d_ptr->button = new MButton(this);
    d_ptr->button->setViewType(MButton::switchType);
    d_ptr->button->setStyleName("CommonRightSwitch");
    d_ptr->button->setObjectName("BluetoothTrustedButton");
    d_ptr->button->setCheckable(true);
    layout->addItem(d_ptr->button);
    layout->setAlignment(d_ptr->button, Qt::AlignCenter);
}

BluetoothTrustPanel::~BluetoothTrustPanel()
{
    delete d_ptr;
}

bool BluetoothTrustPanel::isTrusted() const
{
    return d_ptr->button->isChecked();
}

void BluetoothTrustPanel::setTrusted(bool trusted)
{
    d_ptr->button->setChecked(trusted);
}

void BluetoothTrustPanel::setEnabled(bool enabled)
{
    if (enabled) {
        d_ptr->button->removeEventFilter(this);
    } else {
        d_ptr->button->installEventFilter(this);
    }
}

// a disabled panel swallows clicks and explains why
bool BluetoothTrustPanel::eventFilter(QObject *, QEvent *event)
{
    bool handled = false;
    QEvent::Type type = event->type();
    if (type == QEvent::FocusIn || type == QEvent::GrabMouse
        || type == QEvent::GraphicsSceneMousePress || type == QEvent::UngrabMouse) {
        handled = true;
    } else if (type == QEvent::GraphicsSceneMouseRelease) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_bt_pairing_ongoing"), "icon-m-bluetooth");
        handled = true;
    }
    return handled;
}

}
