#include "mydevicesettingsview.h"
#include "mydevicesettingsview_p.h"
#include "bluetoothadapter.h"
#include "simpleframe.h"
#include "simpleinformationbanner.h"
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MTextEdit>
#include <QGraphicsLinearLayout>

namespace ConnUi {

bool MyDeviceSettingsView::save()
{
    Q_D(MyDeviceSettingsView);
    if (d->nameEdit->text().isEmpty()) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_bt_empty_device_name"));
        return false;
    }
    d->adapter.setName(d->nameEdit->text());
    return true;
}

MyDeviceSettingsView::MyDeviceSettingsView(BluetoothAdapter &adapter, MWidget *parent)
    : MWidget(parent),
      d_ptr(new MyDeviceSettingsViewPrivate(adapter, this))
{
    createContent();
}

void MyDeviceSettingsView::createContent()
{
    Q_D(MyDeviceSettingsView);
    SimpleFrame *nameFrame = new SimpleFrame(qtTrId("qtn_conn_bt_device_name"));
    d->nameEdit = new MTextEdit(MTextEditModel::SingleLine, d->adapter.name(), nameFrame);
    d->nameEdit->setStyleName("CommonSingleInputFieldLabeled");
    d->nameEdit->setObjectName("MyDeviceNameEdit");
    d->nameEdit->setInputMethodCorrectionEnabled(false);
    nameFrame->setContent(d->nameEdit);
    connect(d->nameEdit, SIGNAL(textChanged()), d, SLOT(nameEditChanged()));

    MLabel *addressTitle = new MLabel(qtTrId("qtn_conn_bt_bluetooth_address"));
    addressTitle->setStyleName("CommonTitle");
    MLabel *addressLabel = new MLabel(d->adapter.address());
    addressLabel->setStyleName("CommonSubTitle");
    MWidgetController *addressPanel = new MWidgetController;
    addressPanel->setStyleName("CommonPanel");
    QGraphicsLinearLayout *addressLayout = new QGraphicsLinearLayout(Qt::Vertical);
    addressLayout->setContentsMargins(0, 0, 0, 0);
    addressLayout->setSpacing(0);
    addressPanel->setLayout(addressLayout);
    addressLayout->addItem(addressTitle);
    addressLayout->addItem(addressLabel);
    addressLayout->addStretch();

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(nameFrame);
    spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(addressPanel);
}

void MyDeviceSettingsViewPrivate::nameEditChanged()
{
    Q_Q(MyDeviceSettingsView);
    if (nameEdit->text().isEmpty()) {
        emit q->mandatoryValuesProvided(false);
    } else {
        emit q->mandatoryValuesProvided(true);
    }
}

MyDeviceSettingsViewPrivate::MyDeviceSettingsViewPrivate(BluetoothAdapter &adapter, MyDeviceSettingsView *view)
    : QObject(view),
      adapter(adapter),
      nameEdit(0),
      q_ptr(view)
{
}

MyDeviceSettingsViewPrivate::~MyDeviceSettingsViewPrivate()
{
}

MyDeviceSettingsView::~MyDeviceSettingsView()
{
}

}
