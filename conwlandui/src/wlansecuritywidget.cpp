#include "wlansecuritywidget.h"
#include "wlansecuritywidget_p.h"
#include "pskpropertymapper.h"
#include "wapicertificatemodel.h"
#include "wapipresharedkeytextedit.h"
#include "wapipskpropertymapper.h"
#include "wepkeytextedit.h"
#include "wpapsktextedit.h"
#include <certificatemodel.h>
#include <connectivitysettings.h>
#include <propertyeditormanager.h>
#include <simplecheckboxlabel.h>
#include <simpleframe.h>
#include <wlanproperties.h>
#include <MButton>
#include <MComboBox>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <MTextEdit>
#include <QStringListModel>

namespace ConnUi {

void WlanSecurityWidgetPrivate::propertyChanged(const QString &property)
{
    QString defaultKey = manager->propertyValue("wlan_wepdefkey").toString();
    if (defaultKey.isEmpty()) {
        defaultKey = "1";
    }
    if (property == "wlan_wepdefkey") {
        wepDefaultKeyChanged(manager->propertyValue(property).toInt());
    } else if (security == WLANProperties::SecurityValueWep
               && property.contains("wlan_wepkey") && property.endsWith(defaultKey)) {
        if (!widgets.isEmpty()) {
            SimpleFrame *frame = qobject_cast<SimpleFrame *>(widgets[0]);
            if (frame) {
                WepKeyTextEdit *edit = qobject_cast<WepKeyTextEdit *>(frame->content());
                if (edit) {
                    if (manager->propertyValue(property).toString() != edit->text()) {
                        edit->setText(manager->propertyValue(property).toString());
                    }
                }
            }
        }
    } else if (property == "wlan_security") {
        securityModeChanged(manager->propertyValue(property).toString());
    } else if (property == "EAP_default_type") {
        QString type = eap.valueToType(manager->propertyValue(property).toInt());
        wpaEapTypeChanged(type);
    } else if (property == "PEAP_tunneled_eap_type") {
        QString method = eap.valueToMethod(manager->propertyValue(property).toInt());
        wpaEapMethodChanged(method);
    } else if (property == "EAP_GTC_identity") {
        manager->setPropertyValue("EAP_MSCHAPV2_username", manager->propertyValue("EAP_GTC_identity"));
    } else if (property == "EAP_MSCHAPV2_username") {
        manager->setPropertyValue("EAP_GTC_identity", manager->propertyValue("EAP_MSCHAPV2_username"));
    } else if (property == "EAP_GTC_passcode") {
        manager->setPropertyValue("EAP_MSCHAPV2_password", manager->propertyValue("EAP_GTC_passcode"));
    } else if (property == "EAP_MSCHAPV2_password") {
        manager->setPropertyValue("EAP_GTC_passcode", manager->propertyValue("EAP_MSCHAPV2_password"));
    } else if (property == "WAPI_EC_CS_selected_ca_subject_common_name") {
        // The user certificates depend on the root certificate
        userCertificateCombo->setCurrentIndex(0);
        manager->setPropertyValue("WAPI_EC_CS_selected_client_subject_common_name", QVariant());
        QByteArray root = manager->propertyValue("WAPI_EC_CS_selected_ca_subject_common_name").toByteArray();
        userCertificates->setUserCertificateFilter(root);
        manager->bindEditor(userCertificateCombo, "WAPI_EC_CS_selected_client_subject_common_name", userCertificates, 1);
    }
}

// NONMATCHING: d_ptr->securityCombo is loaded before the test of index, not after it in both branches.
void WlanSecurityWidget::networkModeChanged(bool adhoc)
{
    int index = d_ptr->securityCombo->currentIndex();
    if (adhoc) {
        d_ptr->securityCombo->setItemModel(d_ptr->adhocModel);
        MComboBox *combo = d_ptr->securityCombo;
        if (index > 1) {
            // Ad hoc networks know only the first two methods
            combo->setCurrentIndex(0);
            QString security;
            security = WLANProperties::SecurityValueNone;
            d_ptr->securityModeChanged(security);
        } else {
            combo->setCurrentIndex(index);
        }
    } else {
        d_ptr->securityCombo->setItemModel(d_ptr->infrastructureModel);
        d_ptr->securityCombo->setCurrentIndex(index);
    }
}

void WlanSecurityWidgetPrivate::securityModeChanged(const QString &mode)
{
    if (mode == security) {
        return;
    }
    q_ptr->setVisible(false);
    foreach (MWidget *widget, widgets) {
        layout->animatedDeleteItem(widget);
    }
    widgets.clear();
    keptWidgets.clear();
    security = mode;
    if (security == WLANProperties::SecurityValueNone) {
        createOpenWidgets();
        singlePolicy->activate();
    } else if (security == WLANProperties::SecurityValueWep) {
        const int index = manager->propertyValue("wlan_wepdefkey").toInt();
        createWepWidgets(index);
        singlePolicy->activate();
    } else if (security == WLANProperties::SecurityValueWpaPsk) {
        createWpaPskWidgets();
        singlePolicy->activate();
    } else if (security == WLANProperties::SecurityValueWpaEap) {
        createWpaEapWidgets();
        listPolicy->activate();
    } else if (security == WLANProperties::SecurityValueWapiPsk) {
        createWapiPskWidgets();
        listPolicy->activate();
    } else if (security == WLANProperties::SecurityValueWapiCert) {
        createWapiCertificateWidgets();
        listPolicy->activate();
    }
    q_ptr->setVisible(true);
}

void WlanSecurityWidgetPrivate::createWpaEapWidgets()
{
    QStringList types = eap.types();
    QStringList names = eap.typeNames(types);
    QVariantList values = eap.typeValues(types);
    if (!manager->propertyValue("EAP_default_type").isValid() && values.size() > 0) {
        manager->setPropertyValue("EAP_default_type", values[0]);
    }
    eapTypeCombo = qobject_cast<MComboBox *>(manager->createEditor("EAP_default_type", names, values));
    if (eapTypeCombo) {
        eapTypeCombo->setTitle(qtTrId("qtn_conn_wpa_eap_type"));
        eapTypeCombo->setIconVisible(false);
    } else {
        qWarning("Unable to create wpaEapTypeComboBox!");
    }
    addWidget(eapTypeCombo);
    createCertificateWidgets();
    QString type = eap.valueToType(manager->propertyValue("EAP_default_type").toInt());
    wpaEapTypeChanged(type);
}

void WlanSecurityWidgetPrivate::createWapiPskWidgets()
{
    QStringList names;
    names << qtTrId("qtn_conn_wapi_psk_ascii");
    names << qtTrId("qtn_conn_wapi_psk_hex");
    QVariantList values;
    values << 0;
    values << 1;
    if (!manager->properties().contains("wapi_key_type")) {
        manager->setPropertyValue("wapi_key_type", 0);
    }
    MComboBox *keyType = qobject_cast<MComboBox *>(manager->createEditor("wapi_key_type", names, values));
    if (keyType) {
        keyType->setTitle(qtTrId("qtn_conn_wapi_psk_type"));
        addWidget(keyType);
    } else {
        qWarning("Unable to create wlan security combo box!");
    }
    connect(keyType, SIGNAL(currentIndexChanged(int)), this, SLOT(wapiKeyTypeChanged(int)));

    wapiKeyEdit = new WapiPresharedKeyTextEdit;
    if (manager->properties().contains("wapi_key_type")
        && manager->propertyValue("wapi_key_type").isValid()
        && manager->propertyValue("wapi_key_type").toInt() == 1) {
        wapiKeyEdit->setHexMode();
        wapiKeyEdit->setText(manager->propertyValue("EAP_wpa_preshared_key").toByteArray().toHex().constData());
    } else {
        wapiKeyEdit->setText(manager->propertyValue("EAP_wpa_preshared_key").toString());
    }
    wapiKeyEdit->setStyleName("CommonSingleInputFieldLabeled");
    wapiKeyEdit->setObjectName("WapiPskEdit");
    wapiPskMapper = new WapiPskPropertyMapper(wapiKeyEdit);
    manager->bindEditor(wapiKeyEdit, wapiPskMapper);
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wapi_psk"));
    frame->setContent(wapiKeyEdit);
    addWidget(frame);
}

void WlanSecurityWidgetPrivate::createWapiCertificateWidgets()
{
    if (!rootCertificates) {
        rootCertificates = new WapiCertificateModel(this);
        rootCertificates->setFilter(WapiCertificateModel::RootCertificates);
    }
    rootCertificateCombo = new MComboBox;
    rootCertificateCombo->setStyleName("CommonComboBox");
    rootCertificateCombo->setItemModel(rootCertificates);
    rootCertificateCombo->setTitle(qtTrId("qtn_conn_select_root_cert"));
    manager->bindEditor(rootCertificateCombo, "WAPI_EC_CS_selected_ca_subject_common_name", rootCertificates, 1);
    addWidget(rootCertificateCombo);

    if (!userCertificates) {
        userCertificates = new WapiCertificateModel(this);
        userCertificates->setFilter(WapiCertificateModel::UserCertificates);
        QByteArray root = manager->propertyValue("WAPI_EC_CS_selected_ca_subject_common_name").toByteArray();
        userCertificates->setUserCertificateFilter(root);
    }
    userCertificateCombo = new MComboBox;
    userCertificateCombo->setStyleName("CommonComboBox");
    userCertificateCombo->setItemModel(userCertificates);
    userCertificateCombo->setTitle(qtTrId("qtn_conn_select_client_cert"));
    manager->bindEditor(userCertificateCombo, "WAPI_EC_CS_selected_client_subject_common_name", userCertificates, 1);
    addWidget(userCertificateCombo);
}

void WlanSecurityWidgetPrivate::createWpaPskWidgets()
{
    WpaPskTextEdit *edit = new WpaPskTextEdit;
    if (manager->properties().contains("EAP_wpa_preshared_passphrase")
        && manager->propertyValue("EAP_wpa_preshared_passphrase").isValid()) {
        edit->setText(manager->propertyValue("EAP_wpa_preshared_passphrase").toString());
    } else if (manager->properties().contains("EAP_wpa_preshared_key")
               && manager->propertyValue("EAP_wpa_preshared_key").isValid()) {
        edit->setText(manager->propertyValue("EAP_wpa_preshared_key").toByteArray().toHex().constData());
    }
    edit->setStyleName("CommonSingleInputFieldLabeled");
    edit->setObjectName("WpaPskEdit");
    pskMapper = new PskPropertyMapper(edit);
    manager->bindEditor(edit, pskMapper);
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wpa_pre_shared"), q_ptr);
    frame->setContent(edit);
    widgets.append(frame);
    singlePolicy->addItem(frame);
    singlePolicy->addItem(addSpacer());
}

void WlanSecurityWidgetPrivate::wpaEapTypeChanged(const QString &type)
{
    if (security == WLANProperties::SecurityValueWpaEap) {
        q_ptr->setVisible(false);
        keptWidgets.clear();
        keptWidgets.append(eapTypeCombo);
        keptWidgets.append(certificateCombo);
        filterWidgets();
        eapType = type;
        if (eapType != WlanWpaEap::TypeTls) {
            createWpaEapMethodWidgets();
        }
        q_ptr->setVisible(true);
    }
}

void WlanSecurityWidgetPrivate::createWpaEapMethodWidgets()
{
    QStringList methods = eap.methods(eapType);
    QStringList names = eap.methodNames(methods);
    QVariantList values = eap.methodValues(methods);
    if (!manager->propertyValue("PEAP_tunneled_eap_type").isValid() && values.size() > 0) {
        manager->setPropertyValue("PEAP_tunneled_eap_type", values[0]);
    }
    eapMethodCombo = qobject_cast<MComboBox *>(manager->createEditor("PEAP_tunneled_eap_type", names, values));
    if (eapMethodCombo) {
        eapMethodCombo->setTitle(qtTrId("qtn_conn_eap_method"));
        eapMethodCombo->setIconVisible(false);
        if (eapMethodCombo->currentIndex() < 0) {
            eapMethodCombo->setCurrentIndex(0);
        }
        addWidget(eapMethodCombo);
    } else {
        qWarning("Unable to create wpaEapMethodComboBox!");
    }
    QString method = eap.valueToMethod(manager->propertyValue("PEAP_tunneled_eap_type").toInt());
    wpaEapMethodChanged(method);
}

void WlanSecurityWidgetPrivate::wpaEapMethodChanged(const QString &method)
{
    if (security != WLANProperties::SecurityValueWpaEap || eapType == WlanWpaEap::TypeTls) {
        return;
    }
    q_ptr->setVisible(false);
    keptWidgets.append(eapMethodCombo);
    filterWidgets();
    eapMethod = method;
    if (eapMethod == WlanWpaEap::MethodEapGtc) {
        createUsernameWidgets("EAP_GTC_identity");
        createPromptWidgets();
        createPasswordWidgets("EAP_GTC_passcode");
    } else {
        createUsernameWidgets("EAP_MSCHAPV2_username");
        createPromptWidgets();
        createPasswordWidgets("EAP_MSCHAPV2_password");
    }
    passwordVisible = true;
    promptPasswordChanged(manager->propertyValue("EAP_MSCHAPV2_password_prompt").toBool());
    q_ptr->setVisible(true);
}

void WlanSecurityWidgetPrivate::wepDefaultKeyChanged(int index)
{
    if (security == WLANProperties::SecurityValueWep) {
        q_ptr->setVisible(false);
        foreach (MWidget *widget, widgets) {
            layout->animatedDeleteItem(widget);
        }
        widgets.clear();
        keptWidgets.clear();
        createWepWidgets(index);
        q_ptr->setVisible(true);
    }
}

void WlanSecurityWidgetPrivate::createWepWidgets(int index)
{
    WepKeyTextEdit *edit = new WepKeyTextEdit;
    edit->setStyleName("CommonSingleInputFieldLabeled");
    edit->setObjectName("WepEdit");
    switch (index) {
    case 1:
        manager->bindEditor(edit, "wlan_wepkey1", QVariant::String);
        break;
    case 2:
        manager->bindEditor(edit, "wlan_wepkey2", QVariant::String);
        break;
    case 3:
        manager->bindEditor(edit, "wlan_wepkey3", QVariant::String);
        break;
    case 4:
        manager->bindEditor(edit, "wlan_wepkey4", QVariant::String);
        break;
    default:
        manager->bindEditor(edit, "wlan_wepkey1", QVariant::String);
        break;
    }
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wep_key"), q_ptr);
    frame->setContent(edit);
    widgets.append(frame);
    singlePolicy->addItem(frame);
    singlePolicy->addItem(addSpacer());
}

void WlanSecurityWidgetPrivate::createCertificateWidgets()
{
    CertificateModel *certificates = new CertificateModel(this);
    certificateCombo = new MComboBox;
    certificateCombo->setStyleName("CommonComboBox");
    certificateCombo->setItemModel(certificates);
    certificateCombo->setTitle(qtTrId("qtn_conn_select_certificate"));
    if (!manager->propertyValue("EAP_TLS_PEAP_client_certificate_file").isValid()) {
        manager->setPropertyValue("EAP_TLS_PEAP_client_certificate_file", "");
    }
    manager->bindEditor(certificateCombo, "EAP_TLS_PEAP_client_certificate_file", certificates, 1);
    addWidget(certificateCombo);
}

void WlanSecurityWidgetPrivate::createUsernameWidgets(const QString &property)
{
    MTextEdit *edit = qobject_cast<MTextEdit *>(manager->createEditor(property, QVariant::String));
    if (edit) {
        MSeparator *separator = new MSeparator(0, Qt::Horizontal);
        separator->setStyleName("CommonItemDivider");
        addWidget(separator);
        listPolicy->addItem(addSpacer());
        edit->setStyleName("CommonSingleInputFieldLabeled");
        edit->setObjectName("UserNameEdit");
        SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_username"), q_ptr);
        frame->setContent(edit);
        addWidget(frame);
        listPolicy->addItem(addSpacer());
    }
}

void WlanSecurityWidgetPrivate::createPasswordWidgets(const QString &property)
{
    MTextEdit *edit = qobject_cast<MTextEdit *>(manager->createEditor(property, QVariant::String));
    if (edit) {
        edit->setStyleName("CommonSingleInputFieldLabeled");
        edit->setObjectName("PasswordEdit");
        edit->setInputMethodPredictionEnabled(false);
        edit->setInputMethodCorrectionEnabled(false);
        edit->setInputMethodAutoCapitalizationEnabled(false);
        edit->setEchoMode(MTextEditModel::Password);
        passwordFrame = new SimpleFrame(qtTrId("qtn_conn_password"), q_ptr);
        passwordFrame->setContent(edit);
        addWidget(passwordFrame);
        listPolicy->addItem(addSpacer());
    }
}

WlanSecurityWidgetPrivate::~WlanSecurityWidgetPrivate()
{
    delete pskMapper;
    delete wapiPskMapper;
    delete passwordFrame;
}

MWidgetController *WlanSecurityWidgetPrivate::addSpacer()
{
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    widgets.append(spacer);
    return spacer;
}

void WlanSecurityWidgetPrivate::createPromptWidgets()
{
    MButton *prompt = qobject_cast<MButton *>(manager->createEditor("EAP_MSCHAPV2_password_prompt", QVariant::Bool));
    prompt->setStyleName("CommonRightSwitch");
    prompt->setObjectName("PromptPasswordSwitch");
    SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(prompt, qtTrId("qtn_conn_prompt_password"));
    connect(prompt, SIGNAL(toggled(bool)), this, SLOT(promptPasswordChanged(bool)));
    addWidget(label);
}

void WlanSecurityWidgetPrivate::filterWidgets()
{
    foreach (MWidget *widget, widgets) {
        if (!keptWidgets.contains(widget)) {
            layout->animatedDeleteItem(widget);
            widgets.removeAt(widgets.indexOf(widget));
        }
    }
}

WlanSecurityWidget::~WlanSecurityWidget()
{
    // d_ptr is a child object
    delete d_ptr->securityCombo;
    d_ptr->securityCombo = 0;
    delete d_ptr->infrastructureModel;
    delete d_ptr->adhocModel;
}

WlanSecurityWidgetPrivate::WlanSecurityWidgetPrivate(WlanSecurityWidget *q)
    : QObject(q),
      q_ptr(q),
      manager(0),
      layout(0),
      listPolicy(0),
      singlePolicy(0),
      securityCombo(0),
      eapTypeCombo(0),
      eapMethodCombo(0),
      certificateCombo(0),
      infrastructureModel(0),
      adhocModel(0),
      security(WLANProperties::SecurityValueNone),
      pskMapper(0),
      wapiPskMapper(0),
      wapiKeyEdit(0),
      passwordFrame(0),
      passwordVisible(false),
      rootCertificateCombo(0),
      rootCertificates(0),
      userCertificateCombo(0),
      userCertificates(0)
{
}

void WlanSecurityWidgetPrivate::wapiKeyTypeChanged(int modelIndex)
{
    if ((security == WLANProperties::SecurityValueWapiPsk || security == WLANProperties::SecurityValueWapiCert) && wapiKeyEdit) {
        wapiKeyEdit->clear();
        if (modelIndex == 1) {
            wapiKeyEdit->setHexMode();
        } else {
            wapiKeyEdit->setAsciiMode();
        }
        wapiKeyEdit->setFocus();
    }
}

void WlanSecurityWidgetPrivate::addWidget(MWidget *widget)
{
    listPolicy->addItem(widget);
    widgets.append(widget);
}

WlanSecurityWidget::WlanSecurityWidget(PropertyEditorManager *manager, QGraphicsItem *parent)
    : MWidget(parent),
      d_ptr(new WlanSecurityWidgetPrivate(this))
{
    d_ptr->manager = manager;
    manager->setButtonGroupLimit(1);
    d_ptr->securityCombo = 0;
    d_ptr->eapTypeCombo = 0;
    d_ptr->eapMethodCombo = 0;
    d_ptr->certificateCombo = 0;
    connect(d_ptr->manager, SIGNAL(propertyChanged(const QString &)), d_ptr, SLOT(propertyChanged(const QString &)));

    QStringList names;
    names << qtTrId("qtn_conn_none");
    names << qtTrId("qtn_conn_wep");
    names << qtTrId("qtn_conn_wpa_pre_shared");
    QVariantList values;
    values << WLANProperties::SecurityValueNone;
    values << WLANProperties::SecurityValueWep;
    values << WLANProperties::SecurityValueWpaPsk;
    names << qtTrId("qtn_conn_wpa_eap");
    values << WLANProperties::SecurityValueWpaEap;
    ConnectivitySettings settings(ConnectivitySettings::NetworkType, "WLAN_INFRA");
    QVariant wapiEnabled = settings.get("wapi_enabled");
    if (wapiEnabled.isValid() && wapiEnabled.toBool()) {
        names << qtTrId("qtn_conn_wapi_psk");
        names << qtTrId("qtn_conn_wapi_cert");
        values << WLANProperties::SecurityValueWapiPsk;
        values << WLANProperties::SecurityValueWapiCert;
    }

    d_ptr->securityCombo = qobject_cast<MComboBox *>(d_ptr->manager->createEditor("wlan_security", names, values));
    if (d_ptr->securityCombo) {
        d_ptr->securityCombo->setTitle(qtTrId("qtn_conn_security_method"));
        d_ptr->securityCombo->setIconVisible(false);
        d_ptr->securityCombo->setObjectName("SecurityCombo");
    } else {
        qWarning("Unable to create wlan security combo box!");
    }
    d_ptr->infrastructureModel = d_ptr->securityCombo->itemModel();
    QStringList adhocNames;
    adhocNames << qtTrId("qtn_conn_none");
    adhocNames << qtTrId("qtn_conn_wep");
    d_ptr->adhocModel = new QStringListModel(adhocNames);

    d_ptr->layout = new MLayout(this);
    d_ptr->layout->setContentsMargins(0, 0, 0, 0);
    setLayout(d_ptr->layout);
    d_ptr->listPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
    d_ptr->singlePolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
    d_ptr->listPolicy->addItem(d_ptr->securityCombo);
    d_ptr->singlePolicy->addItem(d_ptr->securityCombo);

    QVariant security = d_ptr->manager->propertyValue("wlan_security");
    if (!security.isValid()) {
        security = WLANProperties::SecurityValueNone;
    }
    d_ptr->securityModeChanged(security.toString());
}

void WlanSecurityWidgetPrivate::promptPasswordChanged(bool value)
{
    if (value) {
        if (passwordVisible) {
            listPolicy->removeItem(passwordFrame);
            passwordVisible = false;
        }
    } else {
        if (!passwordVisible) {
            listPolicy->insertItem(listPolicy->count() - 1, passwordFrame);
            passwordVisible = true;
        }
    }
}

void WlanSecurityWidgetPrivate::createOpenWidgets()
{
    // An open network needs no widgets
}

}
