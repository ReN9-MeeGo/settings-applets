#include "wpaeapsheet.h"
#include "wpaeapsheet_p.h"
#include <certificatemodel.h>
#include <connectionlistitem.h>
#include <propertyeditormanager.h>
#include <simplecheckboxlabel.h>
#include <simpleframe.h>
#include <MButton>
#include <MComboBox>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MTextEdit>
#include <QDebug>

namespace ConnUi {

WpaEapSheet::WpaEapSheet(const QString &ssid)
    : EasyWlanSheet(ssid),
      d_ptr(new WpaEapSheetPrivate(this))
{
    setStyleName("Inverted");
    createContent();
    d_ptr->createTypeWidgets();
}

WpaEapSheetPrivate::WpaEapSheetPrivate(WpaEapSheet *q)
    : QObject(q),
      q_ptr(q),
      manager(0),
      certificates(0),
      userNameEdit(0),
      promptPassword(0),
      passwordEdit(0),
      policy(0),
      passwordVisible(true)
{
    QVariantMap properties;
    int type = eap.typeValue(WlanWpaEap::TypeTls).toInt();
    properties["EAP_default_type"] = type;
    properties["PEAP_tunneled_eap_type"] = eap.methodValue(WlanWpaEap::MethodEapGtc).toInt();
    properties["EAP_MSCHAPV2_username"] = "";
    properties["EAP_MSCHAPV2_password"] = "";
    properties["EAP_MSCHAPV2_password_prompt"] = false;
    properties["EAP_GTC_identity"] = "";
    properties["EAP_GTC_passcode"] = "";
    properties["EAP_TLS_PEAP_client_certificate_file"] = "";
    manager = new PropertyEditorManager(properties, this);
    manager->setButtonGroupLimit(0);
    connect(manager, SIGNAL(propertyChanged(QString)), this, SLOT(propertyChanged(QString)));
}

void WpaEapSheetPrivate::propertyChanged(const QString &property)
{
    WpaEapSheet *q = q_ptr;
    if (property == "EAP_default_type") {
        foreach (MWidget *widget, widgets) {
            q->deleteItem(widget);
        }
        widgets.clear();
        userNameEdit = 0;
        passwordEdit = 0;
        q->setAcceptEnabled(true);
        createTypeWidgets();
    } else if (property == "PEAP_tunneled_eap_type") {
        // The method selection stays
        while (widgets.size() > 2) {
            q->deleteItem(widgets.takeLast());
        }
        userNameEdit = 0;
        passwordEdit = 0;
        createMethodWidgets();
    } else if (property == "EAP_GTC_identity") {
        manager->setPropertyValue("EAP_MSCHAPV2_username", manager->propertyValue("EAP_GTC_identity"));
    } else if (property == "EAP_MSCHAPV2_username") {
        manager->setPropertyValue("EAP_GTC_identity", manager->propertyValue("EAP_MSCHAPV2_username"));
    } else if (property == "EAP_GTC_passcode") {
        manager->setPropertyValue("EAP_MSCHAPV2_password", manager->propertyValue("EAP_GTC_passcode"));
    } else if (property == "EAP_MSCHAPV2_password") {
        manager->setPropertyValue("EAP_GTC_passcode", manager->propertyValue("EAP_MSCHAPV2_password"));
    }
}

void WpaEapSheetPrivate::createTypeWidgets()
{
    QString type = eap.valueToType(manager->propertyValue("EAP_default_type").toInt());
    if (type != WlanWpaEap::TypeTls) {
        QStringList methods = eap.methods(type);
        QStringList names = eap.methodNames(methods);
        QVariantList values = eap.methodValues(methods);
        if (values.size() > 0) {
            int current = manager->propertyValue("PEAP_tunneled_eap_type").toInt();
            if (!values.contains(current)) {
                manager->setPropertyValue("PEAP_tunneled_eap_type", values[values.size() - 1]);
            }
            MWidget *editor = manager->createEditor("PEAP_tunneled_eap_type", names, values);
            MComboBox *comboBox = qobject_cast<MComboBox *>(editor);
            comboBox->setTitle(qtTrId("qtn_conn_eap_method"));
            addWidget(editor);
        }
        createMethodWidgets();
    }
}

void WpaEapSheetPrivate::createMethodWidgets()
{
    MWidget *spacer = new MWidget;
    spacer->setMinimumSize(0, 0);
    spacer->setMaximumSize(0, 0);
    spacer->setPreferredSize(0, 0);
    addWidget(spacer);

    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    policy = new MLinearLayoutPolicy(layout, Qt::Vertical);

    QString method = eap.valueToMethod(manager->propertyValue("PEAP_tunneled_eap_type").toInt());
    QString userNameProperty;
    QString passwordProperty;
    if (method == WlanWpaEap::MethodEapGtc) {
        userNameProperty = "EAP_GTC_identity";
        passwordProperty = "EAP_GTC_passcode";
    } else {
        userNameProperty = "EAP_MSCHAPV2_username";
        passwordProperty = "EAP_MSCHAPV2_password";
    }

    userNameEdit = qobject_cast<MTextEdit *>(manager->createEditor(userNameProperty, QVariant::String));
    if (userNameEdit) {
        userNameEdit->setStyleName("CommonSingleInputFieldLabeled");
        userNameEdit->setObjectName("UserNameEdit");
        connect(userNameEdit, SIGNAL(textChanged()), this, SLOT(checkCredentials()));
    } else {
        qWarning("Unable to cast username editor to MTextEdit");
    }
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_username"));
    frame->setContent(userNameEdit);
    policy->addItem(frame);

    promptPassword = qobject_cast<MButton *>(manager->createEditor("EAP_MSCHAPV2_password_prompt", QVariant::Bool));
    promptPassword->setObjectName("PromptPasswordButton");
    SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(promptPassword, qtTrId("qtn_conn_prompt_password"));
    connect(promptPassword, SIGNAL(toggled(bool)), this, SLOT(promptPasswordChanged(bool)), Qt::UniqueConnection);
    policy->addItem(label);

    passwordEdit = qobject_cast<MTextEdit *>(manager->createEditor(passwordProperty, QVariant::String));
    if (passwordEdit) {
        passwordEdit->setStyleName("CommonSingleInputFieldLabeled");
        passwordEdit->setObjectName("PasswordEdit");
        passwordEdit->setEchoMode(MTextEditModel::Password);
        connect(passwordEdit, SIGNAL(textChanged()), this, SLOT(checkCredentials()));
    } else {
        qWarning("Unable to cast password editor to MTextEdit");
    }
    if (passwordFrame) {
        delete passwordFrame;
    }
    passwordFrame = new SimpleFrame(qtTrId("qtn_conn_password"));
    passwordFrame->setContent(passwordEdit);
    if (promptPassword->isChecked()) {
        passwordVisible = false;
    } else {
        policy->addItem(passwordFrame);
        passwordVisible = true;
    }
    addWidget(widget);
    checkCredentials();
}

void WpaEapSheetPrivate::promptPasswordChanged(bool value)
{
    if (value) {
        if (passwordVisible) {
            policy->removeItem(passwordFrame);
            passwordVisible = false;
        }
    } else {
        if (!passwordVisible) {
            policy->insertItem(policy->count(), passwordFrame);
            passwordVisible = true;
        }
    }
    checkCredentials();
}

void WpaEapSheetPrivate::checkCredentials()
{
    WpaEapSheet *q = q_ptr;
    bool missing = userNameEdit->text().isEmpty() || (passwordEdit->text().isEmpty() && !promptPassword->isChecked());
    if (missing) {
        q->setAcceptEnabled(false);
    } else {
        q->setAcceptEnabled(true);
    }
}

QList<MWidget *> WpaEapSheet::configurationWidgets()
{
    QList<MWidget *> widgets;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);
    widgets.append(item);

    QStringList types = d_ptr->eap.types();
    MWidget *editor = d_ptr->manager->createEditor("EAP_default_type", d_ptr->eap.typeNames(types), d_ptr->eap.typeValues(types));
    MComboBox *typeBox = qobject_cast<MComboBox *>(editor);
    typeBox->setTitle(qtTrId("qtn_conn_eap_type"));
    widgets.append(editor);

    if (!d_ptr->certificates) {
        d_ptr->certificates = new CertificateModel(this);
    }
    MComboBox *certificate = new MComboBox;
    certificate->setStyleName("CommonComboBox");
    certificate->setItemModel(d_ptr->certificates);
    certificate->setTitle(qtTrId("qtn_conn_select_certificate"));
    d_ptr->manager->bindEditor(certificate, "EAP_TLS_PEAP_client_certificate_file", d_ptr->certificates, 1);
    widgets.append(certificate);
    return widgets;
}

void WpaEapSheetPrivate::addWidget(MWidget *widget)
{
    WpaEapSheet *q = q_ptr;
    widgets.append(widget);
    q->addItem(widget);
}

WpaEapSheetPrivate::~WpaEapSheetPrivate()
{
    delete passwordFrame;
}

WpaEapSheet::~WpaEapSheet()
{
}

QMap<QString, QVariant> WpaEapSheet::properties() const
{
    QMap<QString, QVariant> properties = d_ptr->manager->properties();
    d_ptr->eap.cleanProperties(properties);
    return properties;
}

}
