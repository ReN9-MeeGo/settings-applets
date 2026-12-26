#include "bluetoothsettingsview.h"
#include "bluetoothsettingsview_p.h"
#include "bluetoothadapter.h"
#include "bluetoothmydevicepanel.h"
#include "drilldownitem.h"
#include "simplecheckboxlabel.h"
#include "switchbluetoothonconfirmation.h"
#include <MButton>
#include <MGConfItem>
#include <MImageWidget>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MProgressIndicator>
#include <MSeparator>
#include <QTimer>

namespace ConnUi {

BluetoothSettingsView::BluetoothSettingsView(BluetoothAdapter *adapter, QGraphicsItem *parent)
    : MWidget(parent),
      d_ptr(new BluetoothSettingsViewPrivate(adapter, this))
{
    initWidget();
}

void BluetoothSettingsView::initWidget()
{
    MWidgetController *powerPanel = new MWidgetController(this);
    MLayout *powerLayout = new MLayout(powerPanel);
    powerLayout->setContentsMargins(0, 0, 0, 0);
    powerPanel->setViewType("background");
    powerPanel->setStyleName("CommonPanel");
    powerPanel->setLayout(powerLayout);
    d_ptr->powerPolicy = new MLinearLayoutPolicy(powerLayout, Qt::Horizontal);

    MImageWidget *icon = new MImageWidget(powerPanel);
    icon->setImage("icon-m-bluetooth");
    icon->setStyleName("CommonMainIcon");
    d_ptr->powerPolicy->addItem(icon, Qt::AlignCenter);

    MLabel *label = new MLabel(powerPanel);
    label->setText(qtTrId("qtn_conn_bluetooth"));
    label->setStyleName("CommonSingleTitle");
    d_ptr->powerPolicy->addItem(label);
    d_ptr->powerPolicy->addStretch();

    d_ptr->powerButton = new MButton(powerPanel);
    d_ptr->powerButton->setViewType(MButton::switchType);
    d_ptr->powerButton->setStyleName("CommonRightSwitch");
    d_ptr->powerButton->setObjectName("BluetoothOnOffSwitch");
    d_ptr->powerButton->setCheckable(true);
    d_ptr->updatePoweredStatus();
    d_ptr->powerPolicy->addItem(d_ptr->powerButton, Qt::AlignCenter);

    d_ptr->spinner = new MProgressIndicator(0, MProgressIndicator::spinnerType);
    d_ptr->spinner->setStyleName("CommonListItemSpinnerInverted");
    d_ptr->spinner->setUnknownDuration(true);

    MButton *showButton = new MButton;
    SimpleCheckBoxLabel *showLabel = new SimpleCheckBoxLabel(showButton, qtTrId("qtn_conn_bt_show_in_sm"));
    MGConfItem showItem("/system/osso/connectivity/BT/show_always");
    showButton->setChecked(showItem.value(true).toBool());
    connect(showButton, SIGNAL(toggled(bool)), d_ptr, SLOT(showBluetoothToggled(bool)));

    BluetoothMyDevicePanel *myDevicePanel = new BluetoothMyDevicePanel(d_ptr->adapter);
    connect(myDevicePanel, SIGNAL(deviceNameChangeRequested()), this, SIGNAL(myDeviceSelected()));
    connect(d_ptr->adapter, SIGNAL(propertyChanged(QString)), d_ptr, SLOT(adapterPropertyChanged(QString)));
    connect(d_ptr->powerButton, SIGNAL(toggled(bool)), d_ptr, SLOT(onOffToggled(bool)));

    d_ptr->devicesItem = new DrillDownItem;
    d_ptr->devicesItem->setTitle(qtTrId("qtn_conn_bluetooth_devices"));
    connect(d_ptr->devicesItem, SIGNAL(clicked()), this, SIGNAL(deviceListSelected()));

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->addItem(powerPanel);
    policy->addItem(myDevicePanel);
    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");
    policy->addItem(separator);
    policy->addItem(d_ptr->devicesItem);
    separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");
    policy->addItem(separator);
    policy->addItem(showLabel);
}

void BluetoothSettingsViewPrivate::showBluetoothToggled(bool checked)
{
    MGConfItem showItem("/system/osso/connectivity/BT/show_always");
    showItem.set(checked);
}

BluetoothSettingsViewPrivate::BluetoothSettingsViewPrivate(BluetoothAdapter *adapter, BluetoothSettingsView *view)
    : QObject(view),
      powered(false),
      q_ptr(view),
      adapter(adapter),
      powerButton(0),
      statusTimer(new QTimer(this)),
      powerTimer(new QTimer(this)),
      confirmation(0),
      spinner(0),
      spinnerUsed(false)
{
    statusTimer->setSingleShot(true);
    connect(statusTimer, SIGNAL(timeout()), this, SLOT(statusTimeout()));
    connect(powerTimer, SIGNAL(timeout()), this, SLOT(powerSettingTimeout()));
}

BluetoothSettingsViewPrivate::~BluetoothSettingsViewPrivate()
{
    // later the layout owns the spinner
    if (!spinnerUsed) {
        delete spinner;
    }
}

void BluetoothSettingsViewPrivate::adapterPropertyChanged(const QString &property)
{
    if (property == "powered") {
        updatePoweredStatus();
        updateBluetoothDevicesItem();
    }
}

void BluetoothSettingsViewPrivate::updatePoweredStatus()
{
    bool isPowered = adapter && adapter->isPowered();
    if (powered != isPowered) {
        powerButton->setChecked(isPowered);
        powered = isPowered;
        if (powerPolicy->indexOf(spinner) > 0) {
            powerPolicy->removeItem(spinner);
            powerPolicy->insertItem(3, powerButton, Qt::AlignCenter);
        }
    }
}

void BluetoothSettingsViewPrivate::onOffToggled(bool checked)
{
    if (adapter && adapter->isPowered() != checked) {
        statusTimer->stop();
        if (checked && offlineMode.currentStatus() == OfflineMode::On) {
            confirmation = new SwitchBluetoothOnConfirmation;
            connect(confirmation, SIGNAL(finished(int)), this, SLOT(offlineQueryfinished(int)));
            confirmation->appear();
        } else {
            powerPolicy->removeItem(powerButton);
            powerPolicy->insertItem(3, spinner, Qt::AlignCenter);
            spinnerUsed = true;
            powerTimer->start(100);
        }
    }
}

void BluetoothSettingsViewPrivate::offlineQueryfinished(int result)
{
    if (result == M::CancelButton) {
        powerButton->setChecked(false);
    } else {
        powerTimer->start(100);
    }
    confirmation->deleteLater();
    confirmation = 0;
}

void BluetoothSettingsViewPrivate::powerSettingTimeout()
{
    powerTimer->stop();
    statusTimer->start(3000);
    adapter->setPowered(powerButton->isChecked());
}

void BluetoothSettingsViewPrivate::statusTimeout()
{
    bool isPowered = adapter && adapter->isPowered();
    if (powerButton->isChecked() != isPowered) {
        powerButton->setChecked(isPowered);
    }
}

void BluetoothSettingsView::enterDisplayEvent()
{
    d_ptr->updateBluetoothDevicesItem();
}

void BluetoothSettingsViewPrivate::updateBluetoothDevicesItem()
{
    if (adapter->isPowered()) {
        devicesItem->setEnabled(true);
        return;
    }
    QList<BluetoothDevice> devices = adapter->listDevices();
    bool noDevices = true;
    foreach (BluetoothDevice device, devices) {
        if (device.isPaired() || device.isBlocked()) {
            noDevices = false;
            break;
        }
    }
    devicesItem->setEnabled(!noDevices);
}

BluetoothSettingsView::~BluetoothSettingsView()
{
}

}
