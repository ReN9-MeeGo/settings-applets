#include "paireddevicesettingsview.h"
#include "paireddevicesettingsview_p.h"
#include "bluetoothadapter.h"
#include "bluetoothconnectionmanager.h"
#include "bluetoothdeviceinfoutils.h"
#include "bluetoothtrustpanel.h"
#include "switchbluetoothonconfirmation.h"
#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MTextEdit>
#include <QGraphicsLinearLayout>
#include <offlinemode.h>
#include <simpleframe.h>
#include <simpleinformationbanner.h>

namespace ConnUi {

void PairedDeviceSettingsViewPrivate::devicePropertyChanged(const QString &property)
{
    if (property == "connected") {
        updateConnectButton();
    } else if (property == "uuids") {
        updateProfiles();
        updateConnectButton();
    } else if (property == "trusted") {
        updateTrustedSwitch();
    }
}

void PairedDeviceSettingsViewPrivate::adapterPropertyChanged(const QString &property)
{
    if (property == "powered" && adapter->isPowered()) {
        disconnect(adapter, SIGNAL(propertyChanged(QString)), this, SLOT(adapterPropertyChanged(QString)));
        connectionManager->connect();
    }
}

PairedDeviceSettingsView::PairedDeviceSettingsView(BluetoothDevice &device, BluetoothAdapter *adapter, MWidget *parent)
    : MWidget(parent),
      d_ptr(new PairedDeviceSettingsViewPrivate(device, adapter, this))
{
    connect(&d_ptr->device, SIGNAL(propertyChanged(QString)), d_ptr, SLOT(devicePropertyChanged(QString)));
    createContent();
}

void PairedDeviceSettingsView::createContent()
{
    SimpleFrame *nameFrame = new SimpleFrame(qtTrId("qtn_conn_bt_device_name"));
    d_ptr->nameEdit = new MTextEdit(MTextEditModel::SingleLine, d_ptr->deviceDisplayName(), nameFrame);
    d_ptr->nameEdit->setStyleName("CommonSingleInputFieldLabeled");
    d_ptr->nameEdit->setObjectName("NameEdit");
    d_ptr->nameEdit->setInputMethodCorrectionEnabled(false);
    nameFrame->setContent(d_ptr->nameEdit);
    connect(d_ptr->nameEdit, SIGNAL(textChanged()), d_ptr, SLOT(nameFieldChanged()));

    d_ptr->trustPanel = new BluetoothTrustPanel(d_ptr->device.isTrusted());

    MLabel *profilesTitle = new MLabel(qtTrId("qtn_conn_bt_profiles"));
    profilesTitle->setStyleName("CommonTitle");
    d_ptr->profilesLabel = new MLabel;
    d_ptr->profilesLabel->setStyleName("CommonSubTitle");
    d_ptr->profilesLabel->setWordWrap(true);
    d_ptr->updateProfiles();

    MLabel *addressTitle = new MLabel(qtTrId("qtn_conn_bt_bluetooth_address"));
    addressTitle->setStyleName("CommonTitle");
    MLabel *addressLabel = new MLabel(d_ptr->device.address());
    addressLabel->setStyleName("CommonSubTitle");

    MWidgetController *profilesPanel = new MWidgetController;
    profilesPanel->setStyleName("CommonLargePanel");
    QGraphicsLinearLayout *profilesLayout = new QGraphicsLinearLayout(Qt::Vertical);
    profilesLayout->setContentsMargins(0, 0, 0, 0);
    profilesLayout->setSpacing(0);
    profilesPanel->setLayout(profilesLayout);
    profilesLayout->addItem(profilesTitle);
    profilesLayout->addItem(d_ptr->profilesLabel);

    MWidgetController *addressPanel = new MWidgetController;
    addressPanel->setStyleName("CommonPanel");
    QGraphicsLinearLayout *addressLayout = new QGraphicsLinearLayout(Qt::Vertical);
    addressLayout->setContentsMargins(0, 0, 0, 0);
    addressLayout->setSpacing(0);
    addressPanel->setLayout(addressLayout);
    addressLayout->addItem(addressTitle);
    addressLayout->addItem(addressLabel);

    MWidget *buttons = new MWidget;
    d_ptr->buttonLayout = new QGraphicsLinearLayout(Qt::Vertical);
    d_ptr->buttonLayout->setContentsMargins(0, 0, 0, 0);
    d_ptr->buttonLayout->setSpacing(0);
    buttons->setLayout(d_ptr->buttonLayout);
    d_ptr->updateConnectButton();
    d_ptr->removeButton = new MButton(qtTrId("qtn_conn_bt_remove_pairing"));
    d_ptr->removeButton->setStyleName("CommonSingleButton");
    d_ptr->removeButton->setObjectName("RemovePairingButton");
    connect(d_ptr->removeButton, SIGNAL(clicked()), d_ptr, SLOT(removePairing()));
    d_ptr->buttonLayout->addItem(d_ptr->removeButton);
    d_ptr->buttonLayout->setAlignment(d_ptr->removeButton, Qt::AlignCenter);

    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    setLayout(layout);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(nameFrame);
    spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(d_ptr->trustPanel);
    policy->addItem(profilesPanel);
    policy->addItem(addressPanel);
    spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(buttons, Qt::AlignCenter);
}

void PairedDeviceSettingsViewPrivate::updateConnectButton()
{
    if (!device.isConnected() && !connectionManager->isConnectable()) {
        if (connectButton) {
            delete connectButton;
            connectButton = 0;
        }
        if (removeButton) {
            removeButton->setStyleName("CommonSingleButtonInverted");
        }
        return;
    }
    if (!connectButton) {
        connectButton = new MButton;
        connectButton->setStyleName("CommonSingleButtonInverted");
        connectButton->setObjectName("ConnectButton");
        connect(connectButton, SIGNAL(clicked()), this, SLOT(connectDisconnect()));
        buttonLayout->insertItem(0, connectButton);
        buttonLayout->setAlignment(connectButton, Qt::AlignCenter);
        if (removeButton) {
            removeButton->setStyleName("CommonSingleButtonInverted");
        }
    }
    if (device.isConnected()) {
        connectButton->setText(qtTrId("qtn_conn_bt_disconnect"));
    } else {
        connectButton->setText(qtTrId("qtn_conn_bt_connect"));
    }
}

void PairedDeviceSettingsViewPrivate::connectDisconnect()
{
    if (!view->save()) {
        return;
    }
    if (device.isConnected()) {
        connectionManager->disconnect();
        return;
    }
    if (adapter && !adapter->isPowered()) {
        OfflineMode offlineMode;
        if (offlineMode.currentStatus() == OfflineMode::On) {
            SwitchBluetoothOnConfirmation confirmation;
            confirmation.exec();
            if (confirmation.result() != M::OkButton) {
                return;
            }
        }
        connect(adapter, SIGNAL(propertyChanged(QString)), this, SLOT(adapterPropertyChanged(QString)),
                Qt::UniqueConnection);
        adapter->setPowered(true);
        return;
    }
    connectionManager->connect();
}

bool PairedDeviceSettingsView::save() const
{
    if (d_ptr->nameEdit->text().trimmed().isEmpty()) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_bt_empty_device_name"));
        return false;
    }
    d_ptr->device.setName(d_ptr->nameEdit->text());
    d_ptr->device.setTrusted(d_ptr->trustPanel->isTrusted());
    return true;
}

void PairedDeviceSettingsViewPrivate::updateProfiles()
{
    if (!profilesLabel) {
        return;
    }
    QStringList profiles = BluetoothDeviceInfoUtils::uuidsToProfileNames(device.uuids());
    QString text;
    foreach (QString profile, profiles) {
        if (text.length() > 0) {
            text += ", ";
        }
        text += qtTrId(profile.toUtf8());
    }
    profilesLabel->setText(text);
}

void PairedDeviceSettingsViewPrivate::connectionFailed(QString)
{
    SimpleInformationBanner::show(qtTrId("qtn_conn_bt_connection_failed").arg(device.name()), "icon-m-bluetooth");
}

QString PairedDeviceSettingsViewPrivate::deviceDisplayName() const
{
    if (device.name() == qtTrId("qtn_conn_bt_unnamed_device")) {
        return "";
    }
    return device.name();
}

void PairedDeviceSettingsViewPrivate::nameFieldChanged()
{
    if (nameEdit->text().isEmpty()) {
        emit view->mandatoryValuesProvided(false);
    } else {
        emit view->mandatoryValuesProvided(true);
    }
}

PairedDeviceSettingsViewPrivate::PairedDeviceSettingsViewPrivate(const BluetoothDevice &device, BluetoothAdapter *adapter,
                                                                 PairedDeviceSettingsView *view)
    : device(device),
      adapter(adapter),
      view(view),
      nameEdit(0),
      trustPanel(0),
      connectButton(0),
      removeButton(0),
      connectionManager(new BluetoothConnectionManager(this->device))
{
    connect(connectionManager, SIGNAL(connectionFailed(QString)), this, SLOT(connectionFailed(QString)));
}

PairedDeviceSettingsViewPrivate::~PairedDeviceSettingsViewPrivate()
{
    delete connectionManager;
}

void PairedDeviceSettingsViewPrivate::removePairing()
{
    if (adapter) {
        adapter->removeDevice(device);
    }
    emit view->pairingRemoved();
}

void PairedDeviceSettingsViewPrivate::updateTrustedSwitch()
{
    if (trustPanel) {
        trustPanel->setTrusted(device.isTrusted());
    }
}

PairedDeviceSettingsView::~PairedDeviceSettingsView()
{
    delete d_ptr;
}

}
