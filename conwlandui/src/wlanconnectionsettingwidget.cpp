#include "wlanconnectionsettingwidget.h"
#include "ssidtextedit.h"
#include "wlansecuritywidget.h"
#include "wlanwpaeap.h"
#include <drilldownitem.h>
#include <internetaccesspoint.h>
#include <propertyeditormanager.h>
#include <simpleframe.h>
#include <wlanproperties.h>
#include <MButton>
#include <MComboBox>
#include <MHelpButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <MTextEdit>
#include <QDebug>
#include <QGraphicsLinearLayout>
#include <QRegExp>

namespace ConnUi {

QMap<QString, QVariant> WlanConnectionSettingWidget::properties() const
{
    if (!d_ptr || !d_ptr->manager) {
        qWarning("WlanConnectionSettingWidget: Unable to return properties");
        return QMap<QString, QVariant>();
    }
    QMap<QString, QVariant> properties = d_ptr->manager->properties();
    if (!properties["wlan_wepkey1"].toString().isEmpty()
        && (!properties["wlan_wepdefkey"].isValid() || properties["wlan_wepdefkey"].toInt() < 1)) {
        properties["wlan_wepdefkey"] = 1;
    }
    if (!d_ptr->autoConnectVisible) {
        properties["autoconnect"] = false;
    }
    return properties;
}

WlanConnectionSettingWidget::WlanConnectionSettingWidget(InternetAccessPoint *iap, PropertyEditorManager *manager, MWidget *parent)
    : MWidget(parent),
      d_ptr(new WlanConnectionSettingWidgetPrivate)
{
    d_ptr->iap = iap;
    if (!iap) {
        qWarning("WlanConnectionSettingWidget initialized without IAP");
    }
    d_ptr->manager = manager;
    if (manager) {
        connect(manager, SIGNAL(propertyChanged(const QString&)), this, SLOT(propertyChanged(const QString&)));
    }
    initWidget();
}

void WlanConnectionSettingWidget::initWidget()
{
    const bool isNew = d_ptr->iap->type() == "WLAN_NEW";

    SimpleFrame *nameFrame = new SimpleFrame(qtTrId("qtn_conn_connection_name"));
    d_ptr->nameEdit = qobject_cast<MTextEdit *>(d_ptr->manager->createEditor("name", QVariant::String));
    if (d_ptr->nameEdit) {
        d_ptr->nameEdit->setStyleName("CommonSingleInputFieldLabeled");
        d_ptr->nameEdit->setObjectName("ConnectionNameEdit");
        d_ptr->nameEdit->setInputMethodPredictionEnabled(false);
        d_ptr->nameEdit->setInputMethodCorrectionEnabled(false);
        nameFrame->setContent(d_ptr->nameEdit);
    }

    MWidget *container = new MWidget;
    MLayout *containerLayout = new MLayout;
    containerLayout->setContentsMargins(0, 0, 0, 0);
    container->setLayout(containerLayout);
    MLinearLayoutPolicy *containerPolicy = new MLinearLayoutPolicy(containerLayout, Qt::Vertical);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    containerPolicy->addItem(spacer);
    containerPolicy->addItem(nameFrame);
    if (isNew) {
        SimpleFrame *ssidFrame = new SimpleFrame(qtTrId("qtn_conn_network_name"));
        d_ptr->ssidEdit = new SSIDTextEdit;
        d_ptr->manager->bindEditor(d_ptr->ssidEdit, "wlan_ssid", QVariant::ByteArray);
        d_ptr->ssidEdit->setStyleName("CommonSingleInputFieldLabeled");
        d_ptr->ssidEdit->setObjectName("NetworkNameEdit");
        ssidFrame->setContent(d_ptr->ssidEdit);
        MWidgetController *ssidSpacer = new MWidgetController;
        ssidSpacer->setStyleName("CommonLargeSpacer");
        containerPolicy->addItem(ssidSpacer);
        containerPolicy->addItem(ssidFrame);
        connect(d_ptr->nameEdit, SIGNAL(gainedFocus(Qt::FocusReason)), this, SLOT(connectionNameEditFocused()));
        connect(d_ptr->nameEdit, SIGNAL(textChanged()), this, SLOT(nameChanged()));
    }
    MWidgetController *lowerSpacer = new MWidgetController;
    lowerSpacer->setStyleName("CommonLargeSpacer");
    containerPolicy->addItem(lowerSpacer);

    MLabel *autoConnectTitle = new MLabel(qtTrId("qtn_conn_use_automatically"));
    autoConnectTitle->setWordWrap(true);
    autoConnectTitle->setStyleName("CommonSingleTitle");
    d_ptr->autoConnectLabel = new MLabel;
    d_ptr->autoConnectLabel->setWordWrap(true);
    d_ptr->autoConnectLabel->setStyleName("CommonSubText");
    MWidget *labels = new MWidget;
    MLayout *labelsLayout = new MLayout;
    labelsLayout->setContentsMargins(0, 0, 0, 0);
    labels->setLayout(labelsLayout);
    MLinearLayoutPolicy *labelsPolicy = new MLinearLayoutPolicy(labelsLayout, Qt::Vertical);
    labelsPolicy->addItem(autoConnectTitle);
    labelsPolicy->addItem(d_ptr->autoConnectLabel);

    MButton *autoConnect = qobject_cast<MButton *>(d_ptr->manager->createEditor("autoconnect", QVariant::Bool));
    autoConnect->setCheckable(true);
    autoConnect->setViewType(MButton::switchType);
    autoConnect->setStyleName("CommonRightSwitch");
    MWidget *row = new MWidget;
    MLayout *rowLayout = new MLayout;
    rowLayout->setContentsMargins(0, 0, 0, 0);
    row->setLayout(rowLayout);
    MLinearLayoutPolicy *rowPolicy = new MLinearLayoutPolicy(rowLayout, Qt::Horizontal);
    rowPolicy->addItem(labels);
    rowPolicy->addItem(autoConnect);
    MWidgetController *rowSpacer = new MWidgetController;
    rowSpacer->setStyleName("CommonSpacer");
    MWidget *autoConnectWidget = new MWidget;
    MLayout *autoConnectLayout = new MLayout;
    autoConnectLayout->setContentsMargins(0, 0, 0, 0);
    autoConnectWidget->setLayout(autoConnectLayout);
    MLinearLayoutPolicy *autoConnectPolicy = new MLinearLayoutPolicy(autoConnectLayout, Qt::Vertical);
    autoConnectPolicy->addItem(row);
    autoConnectPolicy->addItem(rowSpacer);
    d_ptr->autoConnectWidget = autoConnectWidget;

    d_ptr->manager->setButtonGroupLimit(1);
    QStringList names;
    names << qtTrId("qtn_conn_infrastructure");
    names << qtTrId("qtn_conn_ad_hoc");
    QVariantList values;
    values << "WLAN_INFRA";
    values << "WLAN_ADHOC";
    MWidget *modeWidget = new MWidget;
    QGraphicsLinearLayout *modeLayout = new QGraphicsLinearLayout(Qt::Vertical, modeWidget);
    modeLayout->setContentsMargins(0, 0, 0, 0);
    MComboBox *mode = qobject_cast<MComboBox *>(d_ptr->manager->createEditor("type", names, values));
    if (mode) {
        mode->setTitle(qtTrId("qtn_conn_network_mode"));
        modeLayout->addItem(mode);
        modeLayout->setAlignment(mode, Qt::AlignHCenter);
    }
    d_ptr->networkModeWidget = modeWidget;

    MLayout *topLayout = new MLayout;
    d_ptr->policy = new MLinearLayoutPolicy(topLayout, Qt::Vertical);
    d_ptr->policy->addItem(container);
    d_ptr->autoConnectVisible = false;
    d_ptr->updateAutoConnectVisibility();
    d_ptr->updateNetworkModeVisibility();

    SimpleFrame *securityFrame = new SimpleFrame(qtTrId("qtn_conn_security"));
    d_ptr->securityWidget = new WlanSecurityWidget(d_ptr->manager, 0);
    securityFrame->setContent(d_ptr->securityWidget);
    if (d_ptr->iap->type() == "WLAN_ADHOC") {
        d_ptr->securityWidget->networkModeChanged(true);
    }

    DrillDownItem *advanced = new DrillDownItem;
    advanced->setTitle(qtTrId("qtn_conn_advanced"));
    connect(advanced, SIGNAL(clicked()), this, SIGNAL(advancedButtonClicked()));

    MButton *forget = 0;
    if (!isNew) {
        forget = new MButton(qtTrId("qtn_conn_forget"));
        forget->setStyleName("CommonSingleButton");
        forget->setObjectName("ForgetButton");
        connect(forget, SIGNAL(clicked()), this, SIGNAL(forgetButtonClicked()));
    }

    MSeparator *separator = new MSeparator(0, Qt::Horizontal);
    separator->setStyleName("CommonItemDivider");

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->addItem(topLayout);
    policy->addItem(securityFrame);
    policy->addItem(separator);
    policy->addItem(advanced);
    if (!isNew) {
        policy->addItem(forget);
        policy->setAlignment(forget, Qt::AlignCenter);
    }
    setLayout(layout);
}

void WlanConnectionSettingWidget::propertyChanged(const QString &property)
{
    if (property == "EAP_default_type") {
        WlanWpaEap eap;
        if (eap.valueToType(d_ptr->manager->propertyValue("EAP_default_type").toInt()) == WlanWpaEap::TypeTls) {
            d_ptr->manager->setPropertyValue("PEAP_tunneled_eap_type", 0);
        }
    }
    if (property == "type") {
        d_ptr->securityWidget->networkModeChanged(d_ptr->manager->propertyValue("type").toString() == "WLAN_ADHOC");
        d_ptr->updateAutoConnectVisibility();
        d_ptr->manager->setPropertyValue(WLANProperties::Hidden, false);
    } else if (property == "wlan_security"
               || property == "EAP_default_type"
               || property == "PEAP_tunneled_eap_type"
               || property == "EAP_MSCHAPV2_password_prompt") {
        d_ptr->updateAutoConnectVisibility();
        d_ptr->updateNetworkModeVisibility();
    } else if (property == "autoconnect") {
        d_ptr->updateAutoConnectVisibility();
    }
}

// NONMATCHING: the comparison with WLAN_ADHOC stands in another place, with its branch the other way round.
void WlanConnectionSettingWidgetPrivate::updateAutoConnectVisibility()
{
    QMap<QString, QVariant> properties = manager->properties();
    WlanWpaEap eap;
    if (policy) {
        bool autoConnectable = eap.isAutoConnectable(properties);
        if (properties[WLANProperties::Type] == "WLAN_ADHOC") {
            autoConnectable = false;
        }
        if (autoConnectable) {
            if (!autoConnectVisible) {
                policy->insertItem(1, autoConnectWidget);
                autoConnectVisible = true;
            }
            if (properties[WLANProperties::AutoConnect].toBool()) {
                autoConnectLabel->setText(qtTrId("qtn_conn_info_automatically"));
            } else {
                autoConnectLabel->setText(qtTrId("qtn_conn_info_manually"));
            }
        } else {
            if (autoConnectVisible) {
                policy->removeItem(autoConnectWidget);
                autoConnectVisible = false;
            }
        }
    }
}

void WlanConnectionSettingWidgetPrivate::updateNetworkModeVisibility()
{
    QMap<QString, QVariant> properties = manager->properties();
    QString security = properties[WLANProperties::Security].toString();
    // Ad hoc networks know only these two
    if (security == WLANProperties::SecurityValueNone || security == WLANProperties::SecurityValueWep) {
        if (!networkModeVisible) {
            policy->insertItem(autoConnectVisible ? 2 : 1, networkModeWidget);
            networkModeVisible = true;
        }
    } else if (networkModeVisible) {
        policy->removeItem(networkModeWidget);
        networkModeVisible = false;
    }
}

void WlanConnectionSettingWidget::nameChanged()
{
    if (d_ptr->ssidEdit && d_ptr->nameEdit) {
        static const QRegExp nonAscii("[^\\x0000-\\x007F]");
        const bool usable = !d_ptr->nameEdit->text().contains(nonAscii);
        if (usable) {
            const int size = d_ptr->nameEdit->text().size();
            if (size <= 32 && d_ptr->followName) {
                d_ptr->ssidEdit->setText(d_ptr->nameEdit->text());
            }
        }
    }
}

void WlanConnectionSettingWidget::connectionNameEditFocused()
{
    if (d_ptr->ssidEdit && d_ptr->ssidEdit->text().isEmpty()) {
        d_ptr->followName = true;
    } else {
        d_ptr->followName = false;
    }
}

MWidget *WlanConnectionSettingWidgetPrivate::wrapWithHelpButton(QGraphicsWidget *widget, QString link)
{
    MWidget *panel = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    MHelpButton *button = new MHelpButton(link);
    button->setViewType(MButton::iconType);
    button->setIconID("icon-s-description-inverse");
    button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    // As wide as the button, so that the widget is in the middle
    MWidget *spacer = new MWidget;
    spacer->setSizePolicy(QSizePolicy());
    spacer->setMaximumSize(button->sizeHint(Qt::MaximumSize));
    spacer->setMinimumSize(button->sizeHint(Qt::MinimumSize));
    spacer->setPreferredSize(button->sizeHint(Qt::PreferredSize));
    layout->addStretch();
    layout->addItem(spacer);
    layout->addItem(widget);
    layout->setAlignment(widget, Qt::AlignCenter);
    layout->addStretch();
    layout->addItem(button);
    layout->setAlignment(button, Qt::AlignRight | Qt::AlignVCenter);
    layout->setStretchFactor(widget, 100);
    panel->setLayout(layout);
    return panel;
}

WlanConnectionSettingWidget::~WlanConnectionSettingWidget()
{
    delete d_ptr->autoConnectWidget;
    d_ptr->autoConnectWidget = 0;
    delete d_ptr->networkModeWidget;
    d_ptr->networkModeWidget = 0;
    delete d_ptr;
    d_ptr = 0;
}

MWidget *WlanConnectionSettingWidgetPrivate::createFramePanel(SimpleFrame *frame)
{
    MWidget *panel = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, panel);
    layout->setContentsMargins(0, 0, 0, 0);
    panel->setLayout(layout);
    layout->addItem(frame);
    return panel;
}

}
