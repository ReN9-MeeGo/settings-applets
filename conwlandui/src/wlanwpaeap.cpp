#include "wlanwpaeap.h"
#include "wlanproperties.h"
#include <MGConfItem>
#include <QDebug>
#include <QHash>

namespace ConnUi {

class WlanWpaEapPrivate
{
public:
    void readTypes();

    QHash<QString, QString> paths;    // GConf directory of a type
    QStringList types;
};

const QString WlanWpaEap::TypeTls("TLS");
const QString WlanWpaEap::TypeTtls("TTLS");
const QString WlanWpaEap::TypePeap("PEAP");
const QString WlanWpaEap::MethodEapGtc("EAP_GTC");
const QString WlanWpaEap::MethodEapMsChapV2("EAP_MSCHAPV2");
const QString WlanWpaEap::MethodMsChapV2("MSCHAPV2");

bool WlanWpaEap::isAutoConnectable(const QMap<QString, QVariant> &properties)
{
    QString security = properties[WLANProperties::Security].toString();
    if (security == WLANProperties::SecurityValueNone || security == WLANProperties::SecurityValueWep
        || security == WLANProperties::SecurityValueWpaPsk || security == WLANProperties::SecurityValueWapiPsk
        || security.isEmpty()) {
        return true;
    }
    if (security == WLANProperties::SecurityValueWpaEap) {
        int method = properties["PEAP_tunneled_eap_type"].toInt();
        bool prompt = true;
        if (method) {
            prompt = properties["EAP_MSCHAPV2_password_prompt"].toBool();
        }
        bool certificate = properties["EAP_TLS_PEAP_client_certificate_file"].isValid()
            && !properties["EAP_TLS_PEAP_client_certificate_file"].toString().isEmpty();
        if (method && !prompt && !certificate) {
            return true;
        }
    }
    return false;
}

QStringList WlanWpaEap::typeNames(QStringList types) const
{
    QStringList names;
    foreach (QString type, types) {
        names << typeName(type);
    }
    return names;
}

QString WlanWpaEap::typeName(QString type) const
{
    QString path = d_ptr->paths[type];
    QString key = QString("%1%2").arg(path).arg(QString("/logical_name"));
    MGConfItem item(key);
    if (item.value().isValid()) {
        return qtTrId(item.value().toString().toAscii());
    }
    return "";
}

WlanWpaEap::WlanWpaEap()
    : d_ptr(new WlanWpaEapPrivate())
{
    d_ptr->readTypes();
}

QVariantList WlanWpaEap::typeValues(QStringList types) const
{
    QVariantList values;
    foreach (QString type, types) {
        values << typeValue(type);
    }
    return values;
}

// Removes the settings that the selected type and method do not use.
void WlanWpaEap::cleanProperties(QMap<QString, QVariant> &properties)
{
    QString type = valueToType(properties["EAP_default_type"].toInt());
    if (type == TypeTls) {
        properties.remove("PEAP_tunneled_eap_type");
        properties.remove("EAP_GTC_identity");
        properties.remove("EAP_GTC_passcode");
        properties.remove("EAP_MSCHAPV2_username");
        properties.remove("EAP_MSCHAPV2_password");
        properties.remove("EAP_MSCHAPV2_password_prompt");
    } else {
        QString method = valueToMethod(properties["PEAP_tunneled_eap_type"].toInt());
        if (method == MethodEapGtc) {
            properties.remove("EAP_MSCHAPV2_username");
            properties.remove("EAP_MSCHAPV2_password");
        } else if (method.isEmpty()) {
            properties.remove("EAP_GTC_identity");
            properties.remove("EAP_GTC_passcode");
            properties.remove("EAP_MSCHAPV2_username");
            properties.remove("EAP_MSCHAPV2_password");
            properties.remove("EAP_MSCHAPV2_password_prompt");
            properties.remove("EAP_default_type");
            properties.remove("PEAP_tunneled_eap_type");
        } else {
            properties.remove("EAP_GTC_identity");
            properties.remove("EAP_GTC_passcode");
        }
    }
}

QString WlanWpaEap::valueToType(int value) const
{
    QStringList typeList = types();
    foreach (QString type, typeList) {
        if (typeValue(type).toInt() == value) {
            return type;
        }
    }
    return "";
}

QVariant WlanWpaEap::typeValue(QString type) const
{
    QString path = d_ptr->paths[type];
    QString key = QString("%1%2").arg(path).arg(QString("/value"));
    MGConfItem item(key);
    if (item.value().isValid()) {
        return item.value();
    }
    return QVariant();
}

QVariantList WlanWpaEap::methodValues(QStringList methods) const
{
    QVariantList values;
    foreach (QString method, methods) {
        values << methodValue(method);
    }
    return values;
}

QString WlanWpaEap::valueToMethod(int value) const
{
    QStringList typeList = types();
    foreach (QString type, typeList) {
        QStringList methodList = methods(type);
        foreach (QString method, methodList) {
            if (methodValue(method).toInt() == value) {
                return method;
            }
        }
    }
    return "";
}

QStringList WlanWpaEap::methods(QString type) const
{
    QString path = d_ptr->paths[type];
    QString key = QString("%1%2").arg(path).arg(QString("/methods"));
    MGConfItem item(key);
    if (item.value().isValid()) {
        return item.value().toStringList();
    }
    return QStringList();
}

WlanWpaEap::~WlanWpaEap()
{
    delete d_ptr;
}

QString WlanWpaEap::methodName(QString method) const
{
    QString key = QString("%1%2%3%4").arg(QString("/system/osso/connectivity/ui/wpaeap/")).arg(QString("method/"))
        .arg(method).arg(QString("/logical_name"));
    MGConfItem item(key);
    if (item.value().isValid()) {
        return qtTrId(item.value().toString().toAscii());
    }
    return "";
}

// The directory names are "<number>_<type>" or "<type>"; the number is for the order.
inline void WlanWpaEapPrivate::readTypes()
{
    MGConfItem item("/system/osso/connectivity/ui/wpaeap/type");
    QStringList directories = item.listDirs();
    directories.sort();
    foreach (QString directory, directories) {
        QString type = directory.right(directory.size() - (directory.lastIndexOf("/") + 1));
        if (type.contains("_")) {
            type = type.section("_", -1);
        }
        paths[type] = directory;
        types << type;
    }
}

QVariant WlanWpaEap::methodValue(QString method) const
{
    QString key = QString("%1%2%3%4").arg(QString("/system/osso/connectivity/ui/wpaeap/")).arg(QString("method/"))
        .arg(method).arg(QString("/value"));
    MGConfItem item(key);
    if (item.value().isValid()) {
        return item.value();
    }
    return QVariant();
}

QStringList WlanWpaEap::types() const
{
    return d_ptr->types;
}

QStringList WlanWpaEap::methodNames(QStringList methods) const
{
    QStringList names;
    foreach (QString method, methods) {
        names << methodName(method);
    }
    return names;
}

}
