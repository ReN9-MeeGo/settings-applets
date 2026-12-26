#include "internetaccesspoint_p.h"
#include "connectivitysettings.h"
#include "dbusdispatcher.h"
#include <icd/dbus_api.h>
#include <icd/network_api_defines.h>
#include <QStringList>
#include <QUuid>

namespace ConnUi {

InternetAccessPointPrivate::InternetAccessPointPrivate(const QString &id, ConnectivitySettings *connSettings)
{
    if (id.isEmpty() && !connSettings) {
        settings = 0;
        valid = false;
        ownSettings = false;
        return;
    }

    iapId = id;
    valid = true;
    if (!connSettings) {
        settings = new ConnectivitySettings(ConnectivitySettings::Connection, iapId);
        ownSettings = true;
    } else {
        settings = connSettings;
        ownSettings = false;
    }

    data.clear();
    data.append("");
    data.append(uint(0));
    data.append("");
    data.append(type());
    data.append(uint(ICD_NW_ATTR_IAPNAME));
    data.append(iapId.toUtf8());
    if (isAutoConnect()) {
        data[4] = data[4].toUInt() | ICD_NW_ATTR_AUTOCONNECT;
    }
}

bool InternetAccessPointPrivate::isAutoConnect() const
{
    QVariant autoConnect = property("autoconnect");
    return autoConnect.toBool();
}

bool InternetAccessPointPrivate::isKnown() const
{
    if (data.isEmpty() || !data.at(0).toString().isEmpty()) {
        return false;
    }
    QVariant temporary = property("temporary");
    if (temporary.isValid() && temporary.toBool()) {
        return false;
    }
    QVariant unknown = property("unknown");
    if (unknown.isValid() && unknown.toBool()) {
        return false;
    }
    return true;
}

QString InternetAccessPointPrivate::name() const
{
    QVariant name = property("name");
    if (name.isValid()) {
        return name.toString();
    }
    if (data.size() == 6 && !data.at(5).toString().isEmpty()) {
        return data.at(5).toString();
    }
    return id();
}

QString InternetAccessPointPrivate::type() const
{
    QVariant type = property("type");
    if (type.isValid()) {
        return type.toString();
    }
    if (data.size() == 6 && !data.at(3).toString().isEmpty()) {
        return data.at(3).toString();
    }
    return "";
}

QVariant InternetAccessPointPrivate::property(const QString &key) const
{
    QString realKey = aliases.value(key);
    if (realKey.isEmpty()) {
        realKey = key;
    }

    QVariant value;
    if (settings) {
        value = settings->get(realKey);
    }
    if (!value.isValid() && defaults.contains(realKey)) {
        value = defaults.value(realKey);
    }
    return value;
}

InternetAccessPointPrivate::InternetAccessPointPrivate(const QList<QVariant> &configuration)
{
    QString type = configuration.at(3).toString();
    uint attributes = configuration.at(4).toUInt();
    QString networkId = QString::fromUtf8(configuration.at(5).toByteArray());

    valid = true;
    ownSettings = true;
    if (attributes & ICD_NW_ATTR_IAPNAME) {
        iapId = networkId;
        settings = new ConnectivitySettings(ConnectivitySettings::Connection, iapId);
        data = configuration;
    } else {
        iapId = QUuid::createUuid().toString().mid(1, 36);
        settings = new ConnectivitySettings(ConnectivitySettings::Connection, iapId);
        setProperty("temporary", true);
        setProperty("type", type);
        data = configuration;
        data[4] = attributes | ICD_NW_ATTR_IAPNAME;
        data[5] = iapId.toUtf8();
    }
}

InternetAccessPointPrivate::InternetAccessPointPrivate(const InternetAccessPointPrivate &other)
{
    iapId = other.iapId;
    settings = new ConnectivitySettings(ConnectivitySettings::Connection, iapId);
    data = other.data;
    defaults = other.defaults;
    aliases = other.aliases;
    valid = other.valid;
    ownSettings = true;
}

bool InternetAccessPointPrivate::operator==(const InternetAccessPointPrivate &other) const
{
    if (id() == other.id()) {
        return true;
    }
    if (valid && other.valid
        && !data.at(0).toString().isEmpty()
        && !other.data.at(0).toString().isEmpty()
        && data.at(0).toString() == other.data.at(0).toString()
        && data.at(2).toString() == other.data.at(2).toString()) {
        return true;
    }
    return false;
}

void InternetAccessPointPrivate::disconnect()
{
    if (data.size() >= 6) {
        DBusDispatcher *dispatcher = new DBusDispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE);
        QList<QVariant> reply = dispatcher->call(ICD_DBUS_API_DISCONNECT_REQ, uint(ICD_CONNECTION_FLAG_UI_EVENT),
                         data[0], data[1], data[2], data[3], data[4], data[5]);
        dispatcher->deleteLater();
    }
}

int InternetAccessPointPrivate::priority() const
{
    QVariant priority = property("priority");
    if (priority.isValid()) {
        return priority.toInt();
    }
    return 0;
}

InternetAccessPointPrivate::~InternetAccessPointPrivate()
{
    if (ownSettings) {
        delete settings;
        settings = 0;
    }
}

QString InternetAccessPointPrivate::id() const
{
    if (settings) {
        return iapId;
    }
    if (data.size() == 6 && !data.at(5).toString().isEmpty()) {
        return data.at(5).toString();
    }
    return QString();
}

void InternetAccessPointPrivate::connect()
{
    DBusDispatcher *dispatcher = new DBusDispatcher(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE);
    QList<QVariant> networks;
    networks.append(QVariant(data));
    QList<QVariant> reply = dispatcher->call(ICD_DBUS_API_CONNECT_REQ, uint(ICD_CONNECTION_FLAG_UI_EVENT), QVariant(networks));
    dispatcher->deleteLater();
}

QMap<QString, QVariant> InternetAccessPointPrivate::properties() const
{
    if (!settings) {
        return QMap<QString, QVariant>();
    }

    QMap<QString, QVariant> properties;
    QStringList keys = settings->getAllKeys();
    foreach (QString key, keys) {
        properties[key] = settings->get(key);
    }
    return properties;
}

void InternetAccessPointPrivate::setProperty(const QString &key, const QVariant &value)
{
    if (settings) {
        QVariant oldValue = settings->get(key);
        if (!oldValue.isValid() || oldValue != value) {
            settings->set(key, value);
        }
    }
}

bool InternetAccessPointPrivate::deleteConfiguration()
{
    if (!settings) {
        return false;
    }
    settings->remove();
    return true;
}

}
