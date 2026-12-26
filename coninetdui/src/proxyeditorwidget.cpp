#include "proxyeditorwidget.h"
#include "internetaddressvalidator.h"
#include <prefixtextedit.h>
#include <propertyeditormanager.h>
#include <MComboBox>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <MTextEdit>
#include <QGraphicsLinearLayout>
#include <QIntValidator>
#include <QStringList>

#define PROXY_TYPE "proxytype"
#define NO_PROXY "NONE"
#define MANUAL_PROXY "MANUAL"
#define AUTOMATIC_PROXY "AUTOCONF"

namespace ConnUi {

ProxyEditorWidget::ProxyEditorWidget(const InternetAccessPoint &iap)
    : SimpleFrame(qtTrId("qtn_conn_proxies")),
      d_ptr(new ProxyEditorWidgetPrivate)
{
    d_ptr->iap = iap;

    static QList<QString> proxyProperties;
    if (proxyProperties.isEmpty()) {
        proxyProperties << PROXY_TYPE
                        << "proxy_http" << "proxy_http_port"
                        << "proxy_https" << "proxy_https_port"
                        << "proxy_ftp" << "proxy_ftp_port"
                        << "proxy_rtsp" << "proxy_rtsp_port"
                        << "proxy_socks" << "proxy_socks_port"
                        << "omit_proxy"
                        << "autoconf_url";
    }

    QMap<QString, QVariant> values;
    if (d_ptr->iap.isValid()) {
        foreach (QString property, proxyProperties) {
            values[property] = d_ptr->iap.property(property);
            if (property.contains("port") && values[property].isNull()) {
                values[property] = 0;
            }
        }
    } else {
        qWarning("ProxyEditorWidget initialized without IAP");
    }
    d_ptr->checkProperties(values);
    d_ptr->manager = new PropertyEditorManager(values, this);
    connect(d_ptr->manager, SIGNAL(propertyChanged(QString)), this, SLOT(refreshLayout()));

    MWidget *content = new MWidget;
    d_ptr->layout = new MLayout(content);
    d_ptr->layout->setContentsMargins(0, 0, 0, 0);
    content->setLayout(d_ptr->layout);
    d_ptr->noProxyPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
    d_ptr->manualPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
    d_ptr->automaticPolicy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);

    QStringList typeNames;
    typeNames.append(qtTrId("qtn_conn_no_proxy"));
    typeNames.append(qtTrId("qtn_conn_manual_proxy"));
    typeNames.append(qtTrId("qtn_conn_automatic_proxy"));
    QList<QVariant> types;
    types.append(NO_PROXY);
    types.append(MANUAL_PROXY);
    types.append(AUTOMATIC_PROXY);
    d_ptr->manager->setButtonGroupLimit(1);
    MComboBox *typeBox = qobject_cast<MComboBox *>(d_ptr->manager->createEditor(PROXY_TYPE, typeNames, types));

    MWidget *typeWidget = new MWidget;
    QGraphicsLinearLayout *typeLayout = new QGraphicsLinearLayout(Qt::Vertical, typeWidget);
    typeLayout->setContentsMargins(0, 0, 0, 0);
    if (typeBox) {
        typeBox->setTitle(qtTrId("qtn_conn_proxy_configuration"));
        typeLayout->addItem(typeBox);
        typeLayout->setAlignment(typeBox, Qt::AlignHCenter);
    }
    d_ptr->noProxyPolicy->addItem(typeWidget);
    d_ptr->manualPolicy->addItem(typeWidget);
    d_ptr->automaticPolicy->addItem(typeWidget);

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonHeaderDivider");
    d_ptr->manualPolicy->addItem(separator);
    d_ptr->automaticPolicy->addItem(separator);

    d_ptr->addManualProxyWidgets("http", qtTrId("qtn_conn_http_proxy"), "http://");
    d_ptr->addManualProxyWidgets("https", qtTrId("qtn_conn_https_proxy"), "https://");
    d_ptr->addManualProxyWidgets("ftp", qtTrId("qtn_conn_ftp_proxy"), "ftp://");
    d_ptr->addManualProxyWidgets("rtsp", qtTrId("qtn_conn_rtsp_proxy"), "rtsp://");
    d_ptr->addManualProxyWidgets("socks", qtTrId("qtn_conn_socks_proxy"), "socks4://");

    MWidget *urlEditor = d_ptr->createEditorWithFrame(qtTrId("qtn_conn_web_address"), "autoconf_url", QString(), QVariant::String);
    d_ptr->automaticPolicy->addItem(d_ptr->createSpacer());
    d_ptr->automaticPolicy->addItem(urlEditor);

    MWidget *exceptionsEditor = d_ptr->createEditorWithFrame(qtTrId("qtn_conn_no_proxy_for"), "omit_proxy", QString(), QVariant::StringList);
    MWidget *upperSpacer = d_ptr->createSpacer();
    MWidget *lowerSpacer = d_ptr->createSpacer();
    d_ptr->manualPolicy->addItem(upperSpacer);
    d_ptr->manualPolicy->addItem(exceptionsEditor);
    d_ptr->manualPolicy->addItem(lowerSpacer);
    d_ptr->automaticPolicy->addItem(upperSpacer);
    d_ptr->automaticPolicy->addItem(exceptionsEditor);
    d_ptr->automaticPolicy->addItem(lowerSpacer);

    setContent(content);
    refreshLayout();
}

void ProxyEditorWidgetPrivate::checkProperties(QMap<QString, QVariant> &properties) const
{
    QString type = properties[PROXY_TYPE].toString();
    if (!properties[PROXY_TYPE].isValid()
            || (type != NO_PROXY && type != AUTOMATIC_PROXY && type != MANUAL_PROXY)) {
        properties[PROXY_TYPE] = QString(NO_PROXY);
    }
}

void ProxyEditorWidget::refreshLayout()
{
    QString type = d_ptr->manager->propertyValue(PROXY_TYPE).toString();
    if (type == MANUAL_PROXY) {
        if (!d_ptr->proxyShown || d_ptr->automaticShown) {
            d_ptr->proxyShown = true;
            d_ptr->automaticShown = false;
            d_ptr->manualPolicy->activate();
        }
    } else if (type == AUTOMATIC_PROXY) {
        if (!d_ptr->proxyShown || !d_ptr->automaticShown) {
            d_ptr->proxyShown = true;
            d_ptr->automaticShown = true;
            d_ptr->automaticPolicy->activate();
        }
    } else {
        if (d_ptr->proxyShown || d_ptr->automaticShown) {
            d_ptr->proxyShown = false;
            d_ptr->automaticShown = false;
            d_ptr->noProxyPolicy->activate();
        }
    }
}

void ProxyEditorWidgetPrivate::addManualProxyWidgets(const QString &protocol, const QString &label, const QString &prefix)
{
    MWidget *host = createEditorWithFrame(label, "proxy_" + protocol, prefix, QVariant::String);
    MTextEdit *hostEdit = qobject_cast<MTextEdit *>(qobject_cast<SimpleFrame *>(host)->content());
    if (hostEdit) {
        InternetAddressValidator *validator = new InternetAddressValidator(hostEdit);
        validator->setDomainNameAllowed(true);
        hostEdit->setValidator(validator);
    } else {
        qWarning("Proxy host editor was not MTextEdit!");
    }

    MWidget *port = createEditorWithFrame(qtTrId("qtn_conn_port_number"), "proxy_" + protocol + "_port", QString(), QVariant::Int);
    MTextEdit *portEdit = qobject_cast<MTextEdit *>(qobject_cast<SimpleFrame *>(port)->content());
    if (portEdit) {
        portEdit->setInputMethodCorrectionEnabled(false);
        portEdit->setInputMethodAutoCapitalizationEnabled(false);
        portEdit->setInputMethodPredictionEnabled(false);
        portEdit->setContentType(M::NumberContentType);
        portEdit->setValidator(new QIntValidator(0, 65535, portEdit));
    } else {
        qWarning("Proxy port editor was not MTextEdit!");
    }

    MWidget *container = new MWidget;
    MLayout *containerLayout = new MLayout;
    containerLayout->setContentsMargins(0, 0, 0, 0);
    container->setLayout(containerLayout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(containerLayout, Qt::Vertical);
    policy->addItem(createSpacer());
    policy->addItem(host);
    policy->addItem(createSpacer());
    policy->addItem(port);
    policy->addItem(createSpacer());
    manualPolicy->addItem(container);

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");
    manualPolicy->addItem(separator);
}

MWidget *ProxyEditorWidgetPrivate::createEditorWithFrame(const QString &label, const QString &property, const QString &prefix, QVariant::Type type)
{
    MWidget *editor;
    if (!prefix.isEmpty()) {
        PrefixTextEdit *edit = new PrefixTextEdit;
        edit->setPrefix(prefix);
        edit->setInputMethodPredictionEnabled(false);
        edit->setInputMethodCorrectionEnabled(false);
        edit->setInputMethodAutoCapitalizationEnabled(false);
        manager->bindEditor(edit, property, type);
        editor = edit;
    } else {
        editor = manager->createEditor(property, type);
    }
    MWidgetController *controller = qobject_cast<MWidgetController *>(editor);
    if (controller) {
        controller->setStyleName("CommonSingleInputFieldLabeled");
    }
    SimpleFrame *frame = new SimpleFrame(label);
    frame->setContent(editor);
    return frame;
}

MWidget *ProxyEditorWidgetPrivate::createSpacer() const
{
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    return spacer;
}

ProxyEditorWidget::~ProxyEditorWidget()
{
    delete d_ptr;
    d_ptr = 0;
}

QMap<QString, QVariant> ProxyEditorWidget::properties() const
{
    return d_ptr->manager->properties();
}

}
