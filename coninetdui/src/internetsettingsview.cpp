#include "internetsettingsview.h"
#include "internetsettingsview_p.h"
#include "inetsettingsmodel.h"
#include "switchwlanonconfirmation.h"
#include <drilldownitem.h>
#include <offlinemode.h>
#include <simplecheckboxlabel.h>
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>

namespace ConnUi {

InternetSettingsView::InternetSettingsView(InetSettingsModel *model, QGraphicsItem *parent)
    : MWidget(parent),
      d_ptr(new InternetSettingsViewPrivate(this))
{
    if (model) {
        d_ptr->model = model;
        model->setParent(this);
    }
    initWidget();
}

void InternetSettingsView::initWidget()
{
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    d_ptr->enabledPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    d_ptr->disabledPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    connect(d_ptr->model, SIGNAL(internetEnabledChanged(bool)), d_ptr, SLOT(internetEnabledChanged(bool)));

    SimpleCheckBoxLabel *internetLabel = d_ptr->createInternetEnabledButton();
    d_ptr->enabledPolicy->addItem(internetLabel);
    d_ptr->disabledPolicy->addItem(internetLabel);

    SimpleCheckBoxLabel *backgroundLabel = d_ptr->createAllowBackgroundConnectionsButton();
    d_ptr->enabledPolicy->addItem(backgroundLabel);

    SimpleCheckBoxLabel *roamingLabel = d_ptr->createAllowBackgroundConnectionsRoamingButton();
    d_ptr->enabledPolicy->addItem(roamingLabel);

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");
    d_ptr->enabledPolicy->addItem(separator);
    d_ptr->disabledPolicy->addItem(separator);

    DrillDownItem *connectTo = d_ptr->createConnectToButton();
    d_ptr->enabledPolicy->addItem(connectTo);
    d_ptr->disabledPolicy->addItem(connectTo);

    DrillDownItem *knownNetworks = d_ptr->createKnownNetworksButton();
    d_ptr->enabledPolicy->addItem(knownNetworks);
    d_ptr->disabledPolicy->addItem(knownNetworks);

    DrillDownItem *newConnection = d_ptr->createNewConnectionButton();
    d_ptr->enabledPolicy->addItem(newConnection);

    DrillDownItem *dataCounters = d_ptr->createDataCounterButton();
    d_ptr->enabledPolicy->addItem(dataCounters);
    d_ptr->disabledPolicy->addItem(dataCounters);

    d_ptr->internetEnabledChanged(d_ptr->model->internetEnabled());
}

SimpleCheckBoxLabel *InternetSettingsViewPrivate::createAllowBackgroundConnectionsButton()
{
    backgroundButton = new MButton;
    SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(backgroundButton, qtTrId("qtn_conn_keep_connected"));
    label->setInfoText(qtTrId("qtn_conn_allow_bg_normal"));
    label->setHelpPageId("CTX_IDUG_MEEGO_CONN_RESTRICT.html");
    backgroundButton->setChecked(model->allowBackgroundConnections());
    connect(backgroundButton, SIGNAL(toggled(bool)), model, SLOT(setAllowBackgroundConnections(bool)));
    connect(model, SIGNAL(allowBackgroundConnectionsChanged(bool)),
            this, SLOT(allowBackgroundConnectionsChanged(bool)));
    return label;
}

SimpleCheckBoxLabel *InternetSettingsViewPrivate::createAllowBackgroundConnectionsRoamingButton()
{
    roamingButton = new MButton;
    roamingLabel = new SimpleCheckBoxLabel(roamingButton, qtTrId("qtn_conn_keep_connected"));
    roamingLabel->setInfoText(qtTrId("qtn_conn_allow_bg_roaming"));
    roamingLabel->setHelpPageId("CTX_IDUG_MEEGO_CONN_RESTRICT.html");
    roamingButton->setChecked(model->allowBackgroundConnectionsRoaming());
    roamingLabel->setEnabled(model->allowBackgroundConnections());
    connect(roamingButton, SIGNAL(toggled(bool)), model, SLOT(setAllowBackgroundConnectionsRoaming(bool)));
    connect(model, SIGNAL(allowBackgroundConnectionsRoamingChanged(bool)),
            this, SLOT(allowBackgroundConnectionsRoamingChanged(bool)));
    return roamingLabel;
}

SimpleCheckBoxLabel *InternetSettingsViewPrivate::createInternetEnabledButton()
{
    internetButton = new MButton;
    SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(internetButton, qtTrId("qtn_conn_ic"));
    internetButton->setChecked(model->internetEnabled());
    connect(internetButton, SIGNAL(toggled(bool)), this, SLOT(internetEnabledToggled(bool)));
    connect(model, SIGNAL(internetEnabledChanged(bool)), this, SLOT(internetEnabledChanged(bool)));
    return label;
}

DrillDownItem *InternetSettingsViewPrivate::createKnownNetworksButton()
{
    DrillDownItem *item = new DrillDownItem;
    item->setTitle(qtTrId("qtn_conn_known_networks"));
    connect(item, SIGNAL(clicked()), q_ptr, SIGNAL(editConnectionsClicked()));
    return item;
}

DrillDownItem *InternetSettingsViewPrivate::createDataCounterButton()
{
    DrillDownItem *item = new DrillDownItem;
    item->setTitle(qtTrId("qtn_comm_cellular_counters"));
    connect(item, SIGNAL(clicked()), q_ptr, SIGNAL(dataCountersClicked()));
    return item;
}

DrillDownItem *InternetSettingsViewPrivate::createConnectToButton()
{
    DrillDownItem *item = new DrillDownItem;
    item->setTitle(qtTrId("qtn_conn_sic_title"));
    connect(item, SIGNAL(clicked()), q_ptr, SIGNAL(connectToClicked()));
    return item;
}

DrillDownItem *InternetSettingsViewPrivate::createNewConnectionButton()
{
    DrillDownItem *item = new DrillDownItem;
    item->setTitle(qtTrId("qtn_conn_create_new"));
    connect(item, SIGNAL(clicked()), q_ptr, SIGNAL(createNewConnectionClicked()));
    return item;
}

InternetSettingsViewPrivate::InternetSettingsViewPrivate(InternetSettingsView *q)
    : QObject(q),
      q_ptr(q),
      model(0),
      internetButton(0),
      backgroundButton(0),
      roamingButton(0),
      roamingLabel(0),
      enabledPolicy(0),
      disabledPolicy(0),
      ignoreToggle(false),
      offlineMode(new OfflineMode(this)),
      confirmation(0)
{
}

InternetSettingsViewPrivate::~InternetSettingsViewPrivate()
{
}

void InternetSettingsViewPrivate::internetEnabledChanged(bool enabled)
{
    if (enabled) {
        if (enabledPolicy && !enabledPolicy->isActive()) {
            enabledPolicy->activate();
        }
    } else {
        if (disabledPolicy && !disabledPolicy->isActive()) {
            disabledPolicy->activate();
        }
    }
    if (enabled != internetButton->isChecked()) {
        if (enabled) {
            ignoreToggle = true;
        }
        internetButton->setChecked(enabled);
    }
}

void InternetSettingsViewPrivate::internetEnabledToggled(bool toggled)
{
    if (ignoreToggle) {
        ignoreToggle = false;
        return;
    }
    if (offlineMode->currentStatus() == OfflineMode::On && toggled) {
        confirmation = new SwitchWlanOnConfirmation;
        connect(confirmation, SIGNAL(finished(int)), this, SLOT(offlineQueryfinished(int)));
        confirmation->appear();
    } else {
        model->setInternetEnabled(toggled);
    }
}

void InternetSettingsViewPrivate::offlineQueryfinished(int result)
{
#ifndef NON_MATCHING
    if (result == M::CancelButton) {
#else
    if (result != M::YesButton) {
#endif
        internetButton->setChecked(false);
    } else {
        model->setInternetEnabled(true);
    }
    confirmation->deleteLater();
    confirmation = 0;
}

void InternetSettingsViewPrivate::allowBackgroundConnectionsChanged(bool enabled)
{
    if (backgroundButton) {
        backgroundButton->setChecked(enabled);
    }
    if (roamingLabel) {
        roamingLabel->setEnabled(enabled);
    }
}

void InternetSettingsViewPrivate::allowBackgroundConnectionsRoamingChanged(bool enabled)
{
    if (roamingButton) {
        roamingButton->setChecked(enabled);
    }
}

InternetSettingsView::~InternetSettingsView()
{
    d_ptr = 0;
}

}
