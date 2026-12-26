#include "internetaddresseditorwidget.h"
#include "connectionproperties.h"
#include "internetaddressvalidator.h"
#include <propertyeditormanager.h>
#include <simplecheckboxlabel.h>
#include <simpleinformationbanner.h>
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <MTextEdit>
#include <QGraphicsLinearLayout>
#include <QStringList>

#define AUTOMATIC_DNS "ipv4_autodns"
#define PRIMARY_DNS "ipv4_dns1"
#define SECONDARY_DNS "ipv4_dns2"

namespace ConnUi {

bool InternetAddressEditorWidget::isValid() const
{
    QMap<QString, QVariant> values = d_ptr->manager->properties();
    bool valid = true;
    if ("STATIC" == values["ipv4_type"].toString()) {
        InternetAddressValidator validator(0);
        QString address = values["ipv4_address"].toString();
        QString gateway = values["ipv4_gateway"].toString();
        QString netmask = values["ipv4_netmask"].toString();
        if (!address.isEmpty()) {
            int position = address.size();
            valid = valid && validator.validate(address, position) == QValidator::Acceptable;
        }
        if (!gateway.isEmpty()) {
            int position = gateway.size();
            valid = valid && validator.validate(gateway, position) == QValidator::Acceptable;
        }
        if (!netmask.isEmpty()) {
            int position = netmask.size();
            valid = valid && validator.validate(netmask, position) == QValidator::Acceptable;
        }
    }
    if (!values[AUTOMATIC_DNS].toBool()) {
        InternetAddressValidator validator(0);
        QString primary = values[PRIMARY_DNS].toString();
        QString secondary = values[SECONDARY_DNS].toString();
        if (!primary.isEmpty()) {
            int position = primary.size();
            valid = valid && validator.validate(primary, position) == QValidator::Acceptable;
        }
        if (!secondary.isEmpty()) {
            int position = secondary.size();
            valid = valid && validator.validate(secondary, position) == QValidator::Acceptable;
        }
    }
    if (!valid) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_ic_invalid_ip"));
        return false;
    }
    return true;
}

InternetAddressEditorWidget::InternetAddressEditorWidget(const InternetAccessPoint &iap)
    : SimpleFrame(qtTrId("qtn_conn_ip_addresses")),
      d_ptr(new InternetAddressEditorWidgetPrivate)
{
    d_ptr->iap = iap;
    d_ptr->createPropertyEditorManager();
    d_ptr->manager->setParent(this);
    connect(d_ptr->manager, SIGNAL(propertyChanged(QString)), this, SLOT(propertyChanged(QString)));

    MWidget *addressWidget = new MWidget;
    MLayout *addressLayout = new MLayout;
    addressLayout->setContentsMargins(0, 0, 0, 0);
    addressWidget->setLayout(addressLayout);
    d_ptr->automaticAddressPolicy = new MLinearLayoutPolicy(addressLayout, Qt::Vertical);
    d_ptr->staticAddressPolicy = new MLinearLayoutPolicy(addressLayout, Qt::Vertical);

    MButton *addressSwitch = qobject_cast<MButton *>(d_ptr->manager->createEditor(
            ConnectionProperties::Ipv4AddressType,
            ConnectionProperties::Ipv4AutoAddressValue,
            ConnectionProperties::Ipv4StaticAddressValue));
    if (addressSwitch) {
        addressSwitch->setViewType(MButton::switchType);
        SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(addressSwitch, qtTrId("qtn_conn_auto_retr_ip"), MButton::switchType);
        d_ptr->automaticAddressPolicy->addItem(label);
        d_ptr->staticAddressPolicy->addItem(label);
    }

    MWidget *editor = d_ptr->createAddressEditor(qtTrId("qtn_conn_ip_address"), ConnectionProperties::Ipv4Address);
    d_ptr->staticAddressPolicy->addItem(editor);
    editor = d_ptr->createAddressEditor(qtTrId("qtn_conn_subnet_mask"), ConnectionProperties::Ipv4Netmask);
    d_ptr->staticAddressPolicy->addItem(editor);
    editor = d_ptr->createAddressEditor(qtTrId("qtn_conn_default_gateway"), ConnectionProperties::Ipv4Gateway);
    d_ptr->staticAddressPolicy->addItem(editor);

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");
    d_ptr->staticAddressPolicy->addItem(separator);

    MWidget *dnsWidget = new MWidget;
    MLayout *dnsLayout = new MLayout;
    dnsLayout->setContentsMargins(0, 0, 0, 0);
    dnsWidget->setLayout(dnsLayout);
    d_ptr->manualDnsPolicy = new MLinearLayoutPolicy(dnsLayout, Qt::Vertical);
    d_ptr->automaticDnsPolicy = new MLinearLayoutPolicy(dnsLayout, Qt::Vertical);

    MButton *dnsSwitch = qobject_cast<MButton *>(d_ptr->manager->createEditor(AUTOMATIC_DNS, QVariant::Bool));
    dnsSwitch->setViewType(MButton::switchType);
    SimpleCheckBoxLabel *dnsLabel = new SimpleCheckBoxLabel(dnsSwitch, qtTrId("qtn_conn_auto_retr_dns"), MButton::switchType);
    d_ptr->manualDnsPolicy->addItem(dnsLabel);
    d_ptr->automaticDnsPolicy->addItem(dnsLabel);

    editor = d_ptr->createAddressEditor(qtTrId("qtn_conn_primary_dns"), PRIMARY_DNS);
    d_ptr->manualDnsPolicy->addItem(editor);
    editor = d_ptr->createAddressEditor(qtTrId("qtn_conn_secondary_dns"), SECONDARY_DNS);
    d_ptr->manualDnsPolicy->addItem(editor);

    MWidget *content = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    content->setLayout(layout);
    layout->addItem(addressWidget);
    layout->addItem(dnsWidget);
    setContent(content);
    refreshLayout();
}

void InternetAddressEditorWidgetPrivate::createPropertyEditorManager()
{
    static QStringList addressProperties;
    if (addressProperties.isEmpty()) {
        addressProperties << ConnectionProperties::Ipv4Address
                          << ConnectionProperties::Ipv4Netmask
                          << ConnectionProperties::Ipv4Gateway
                          << PRIMARY_DNS
                          << SECONDARY_DNS;
    }
    static QStringList allProperties;
    if (allProperties.isEmpty()) {
        allProperties << addressProperties
                      << ConnectionProperties::Ipv4AddressType
                      << AUTOMATIC_DNS;
    }

    QMap<QString, QVariant> values;
    if (iap.isValid()) {
        foreach (QString property, allProperties) {
            values[property] = iap.property(property);
        }
    } else {
        qWarning("InternetAddressEditorWidget initialized without IAP");
    }
    manager = new PropertyEditorManager(values);
    if (!manager->propertyValue(ConnectionProperties::Ipv4AddressType).isValid()) {
        manager->setPropertyValue(ConnectionProperties::Ipv4AddressType, ConnectionProperties::Ipv4AutoAddressValue);
    }
    if (!manager->propertyValue(AUTOMATIC_DNS).isValid()) {
        manager->setPropertyValue(AUTOMATIC_DNS, true);
    }
    foreach (QString property, addressProperties) {
        if (!manager->propertyValue(property).isValid()) {
            manager->setPropertyValue(property, "0.0.0.0");
        }
    }
}

void InternetAddressEditorWidget::propertyChanged(const QString &property)
{
    if (property == ConnectionProperties::Ipv4AddressType || property == AUTOMATIC_DNS) {
        refreshLayout();
    }
}

MWidget *InternetAddressEditorWidgetPrivate::createAddressEditor(const QString &label, const QString &property)
{
    MWidget *editor = manager->createEditor(property, QVariant::String);
    MWidgetController *controller = qobject_cast<MWidgetController *>(editor);
    if (controller) {
        controller->setStyleName("CommonSingleInputFieldLabeled");
    }
    SimpleFrame *frame = new SimpleFrame(label);
    frame->setContent(editor);

    MTextEdit *edit = qobject_cast<MTextEdit *>(editor);
    if (!edit) {
        qWarning("IP address editor was not MTextEditor!");
        return frame;
    }
    edit->setContentType(M::NumberContentType);
    edit->setWesternNumericInputEnforced(true);
    edit->setValidator(new InternetAddressValidator(edit));

    MWidget *container = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    layout->addItem(frame);
    layout->addItem(spacer);
    return container;
}

void InternetAddressEditorWidget::refreshLayout()
{
    QString type = d_ptr->manager->propertyValue(ConnectionProperties::Ipv4AddressType).toString();
    bool automaticDns = d_ptr->manager->propertyValue(AUTOMATIC_DNS).toBool();
    if (automaticDns) {
        d_ptr->automaticDnsPolicy->activate();
    } else {
        d_ptr->manualDnsPolicy->activate();
    }
    if (type == ConnectionProperties::Ipv4AutoAddressValue) {
        d_ptr->automaticAddressPolicy->activate();
    } else {
        d_ptr->staticAddressPolicy->activate();
    }
}

InternetAddressEditorWidget::~InternetAddressEditorWidget()
{
    delete d_ptr;
    d_ptr = 0;
}

QMap<QString, QVariant> InternetAddressEditorWidget::properties() const
{
    return d_ptr->manager->properties();
}

}
