#include "servicedconnectionhandler.h"
#include "scanresult.h"
#include <connectivitysettings.h>
#include <QVariant>

namespace ConnUi {

class ServicedConnectionHandlerPrivate
{
public:
    QString readSettingString(QString type, QString key) const;
};

ServicedConnectionHandler::ServicedConnectionHandler()
    : d_ptr(new ServicedConnectionHandlerPrivate)
{
}

ServicedConnectionHandler::~ServicedConnectionHandler()
{
    delete d_ptr;
    d_ptr = 0;
}

QString ServicedConnectionHandlerPrivate::readSettingString(QString type, QString key) const
{
    ConnectivitySettings settings(ConnectivitySettings::ServiceType, type);
    QVariant value = settings.get(key);
    if (!value.isValid()) {
        qWarning("ServicedConnectionHandlerPrivate: Unable to open ConnSettings for %s", type.toAscii().constData());
        return "";
    }
    return value.toString();
}

QString ServicedConnectionHandler::name(QString type, QString id) const
{
    QString key = "custom_ui/" + id + "/name";
    return d_ptr->readSettingString(type, key);
}

QString ServicedConnectionHandler::iconName(QString type, QString id) const
{
    QString key = "custom_ui/" + id + "/type_icon_name";
    return d_ptr->readSettingString(type, key);
}

ScanResult ServicedConnectionHandler::filterScanResult(const ScanResult &result) const
{
    QList<QVariant> configuration = result.configuration();
    QString type = configuration[0].toString();
    QString id = configuration[2].toString();
    QString serviceName = name(type, id);
    ScanResult filtered(result);
    filtered.setConfiguration(configuration, serviceName);
    return filtered;
}

}
