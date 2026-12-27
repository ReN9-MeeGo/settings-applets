#include "otheradvancedsettingswidget.h"
#include "wlanproperties.h"
#include "wlansecurity.h"
#include <propertyeditormanager.h>
#include <simplecheckboxlabel.h>
#include <MButton>
#include <MComboBox>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>

namespace ConnUi {

enum { MaximumAdhocChannel = 11 };

class OtherAdvancedSettingsWidgetPrivate
{
public:
    OtherAdvancedSettingsWidgetPrivate()
        : hasSettings(false)
    {
    }

    PropertyEditorManager *manager;
    bool hasSettings;
};

OtherAdvancedSettingsWidget::OtherAdvancedSettingsWidget(PropertyEditorManager *manager, MWidget *parent)
    : SimpleFrame(qtTrId("qtn_conn_adv_other"), parent),
      d_ptr(new OtherAdvancedSettingsWidgetPrivate)
{
    d_ptr->manager = manager;
    manager->setButtonGroupLimit(0);
    initWidget();
}

void OtherAdvancedSettingsWidget::initWidget()
{
    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);

    if (d_ptr->manager->propertyValue("type").toString() == "WLAN_INFRA") {
        MButton *button = qobject_cast<MButton *>(d_ptr->manager->createEditor(WLANProperties::Hidden, QVariant::Bool));
#ifndef NON_MATCHING
        button->setViewType(MButton::switchType);
#endif
        if (button) {
#ifdef NON_MATCHING
            button->setViewType(MButton::switchType);
#endif
            SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(button, qtTrId("qtn_conn_other"));
            policy->addItem(label);
            d_ptr->hasSettings = true;
        }
    }

    if (d_ptr->manager->propertyValue("type").toString() == "WLAN_ADHOC") {
        QStringList texts;
        texts << qtTrId("qtn_conn_adhoc_automatic");
        MLocale locale;
        for (int i = 1; i <= MaximumAdhocChannel; ++i) {
            texts << locale.formatNumber(i);
        }
        QVariantList values;
        values << 0 << 1 << 2 << 3 << 4 << 5 << 6 << 7 << 8 << 9 << 10 << 11;

        MComboBox *channels = qobject_cast<MComboBox *>(d_ptr->manager->createEditor("wlan_adhoc_channel", texts, values));
        channels->setTitle(qtTrId("qtn_conn_wlan_adhoc_channel"));
        policy->addItem(channels);
        d_ptr->hasSettings = true;
    }

    WlanSecurity::Security security = WlanSecurity::securityFromString(d_ptr->manager->propertyValue("wlan_security").toString());
    if (security == WlanSecurity::WpaPsk || security == WlanSecurity::WpaEap) {
        MButton *button = qobject_cast<MButton *>(d_ptr->manager->createEditor("EAP_wpa2_only_mode", QVariant::Bool));
        button->setViewType(MButton::switchType);
        SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(button, qtTrId("qtn_conn_wpa2_only"));
        policy->addItem(label);
        d_ptr->hasSettings = true;
    }

    setContent(widget);
}

OtherAdvancedSettingsWidget::~OtherAdvancedSettingsWidget()
{
    delete d_ptr;
    d_ptr = 0;
}

bool OtherAdvancedSettingsWidget::hasSettings() const
{
    return d_ptr->hasSettings;
}

}
