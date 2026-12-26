#include "bluetoothmydevicepanel.h"
#include "bluetoothmydevicepanel_p.h"
#include "bluetoothadapter.h"
#include "drilldownitem.h"
#include "simplecheckboxlabel.h"
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>

namespace ConnUi {

void BluetoothMyDevicePanelPrivate::adapterPropertyChanged(const QString &property)
{
    if (property == "name") {
        updateName();
    } else if (property == "discoverable") {
        updateDiscoverable();
    }
}

BluetoothMyDevicePanel::BluetoothMyDevicePanel(BluetoothAdapter *adapter)
    : SimpleFrame(qtTrId("qtn_conn_bt_my_device")),
      d_ptr(new BluetoothMyDevicePanelPrivate(adapter))
{
    d_ptr->nameItem = new DrillDownItem(this);
    d_ptr->nameItem->setTitle(qtTrId("qtn_conn_bt_name_info"));
    connect(d_ptr->nameItem, SIGNAL(clicked()), this, SIGNAL(deviceNameChangeRequested()));

    d_ptr->discoverableButton = new MButton(this);
    d_ptr->discoverableLabel = new SimpleCheckBoxLabel(d_ptr->discoverableButton, qtTrId("qtn_conn_bt_discoverable"));
    d_ptr->discoverableLabel->setObjectName("BluetoothDiscoverableSwitch");

    if (adapter) {
        connect(adapter, SIGNAL(propertyChanged(QString)), d_ptr, SLOT(adapterPropertyChanged(QString)));
    }
    connect(d_ptr->discoverableButton, SIGNAL(toggled(bool)), d_ptr, SLOT(discoverableToggled()));
    d_ptr->updateName();
    d_ptr->updateDiscoverable();

    MWidget *content = new MWidget(this);
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    content->setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->addItem(d_ptr->nameItem);
    policy->addItem(d_ptr->discoverableLabel);
    setContent(content);
}

void BluetoothMyDevicePanelPrivate::updateName()
{
    QString name;
    if (adapter) {
        name = adapter->name();
    }
    nameItem->setSubtitle(name);
}

BluetoothMyDevicePanelPrivate::BluetoothMyDevicePanelPrivate(BluetoothAdapter *adapter)
    : adapter(adapter),
      nameItem(0),
      discoverableButton(0),
      discoverableLabel(0)
{
}

BluetoothMyDevicePanelPrivate::~BluetoothMyDevicePanelPrivate()
{
}

void BluetoothMyDevicePanelPrivate::discoverableToggled()
{
    if (!adapter) {
        return;
    }
    if (discoverableButton->isChecked() && !adapter->isDiscoverable()) {
        adapter->setDiscoverable(true);
    } else if (!discoverableButton->isChecked() && adapter->isDiscoverable()) {
        adapter->setDiscoverable(false);
    }
}

void BluetoothMyDevicePanelPrivate::updateDiscoverable()
{
    if (adapter && adapter->isDiscoverable()) {
        discoverableButton->setChecked(true);
    } else {
        discoverableButton->setChecked(false);
    }
}

BluetoothMyDevicePanel::~BluetoothMyDevicePanel()
{
    delete d_ptr;
}

}
