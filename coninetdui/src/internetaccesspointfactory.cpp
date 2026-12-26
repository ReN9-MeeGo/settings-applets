#include "internetaccesspointfactory.h"
#include "internetaccesspointfactory_p.h"
#include "internetaccesspointtypeinterface.h"
#include "connectionproperties.h"
#include "scanresult.h"
#include "servicedconnectionhandler.h"
#include <connectivitysettings.h>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDBusServiceWatcher>
#include <QDebug>
#include <QDir>
#include <QPluginLoader>
#include <QSet>
#include <QStringList>

#define PLUGIN_DIRECTORY "/usr/lib/conniaptype"
#define CONTROL_PANEL_SERVICE "com.nokia.DuiControlPanel"
#define CONTROL_PANEL_INTERFACE "com.nokia.DuiControlPanelIf"
#define BACKUP_PREFIX "backup-"

namespace ConnUi {

const QString InternetAccessPointFactoryPrivate::internetSettingsService("com.nokia.internetsettings");

static int factoryCount;
static InternetAccessPointFactoryPrivate *sharedPrivate;

InternetAccessPoint InternetAccessPointFactory::create(const ScanResult &result)
{
    InternetAccessPoint accessPoint;
    QString networkType = result.networkType();
    QString id = QString::fromUtf8(result.id());
    if (result.isSaved()) {
        accessPoint = create(id);
        if (accessPoint.isValid()) {
            accessPoint.setData(result.configuration());
        }
    } else if (!result.serviceType().isEmpty()) {
        accessPoint.setData(result.configuration());
        QMap<QString, QVariant> defaults;
        defaults[ConnectionProperties::Name] = d_ptr->serviceHandler->name(result.serviceType(), result.serviceId());
        accessPoint.setDefaults(defaults);
    } else {
        QList<InternetAccessPointTypeInterface *> types = d_ptr->types.values(networkType);
        if (types.isEmpty()) {
            qWarning() << "There was no IAP type plugin to handle IAP type" << networkType;
        } else {
            foreach (InternetAccessPointTypeInterface *type, types) {
                accessPoint = type->createInternetAccessPoint(result.configuration());
                if (accessPoint.isValid()) {
                    break;
                }
            }
            if (accessPoint.isValid()) {
                d_ptr->registerNewInternetAccessPoint(&accessPoint);
                QHash<QString, QVariant> defaults;
                defaults[ConnectionProperties::Ipv4AddressType] = ConnectionProperties::Ipv4AutoAddressValue;
                defaults[ConnectionProperties::ProxyType] = ConnectionProperties::NoProxyValue;
                foreach (QString key, defaults.keys()) {
                    if (!accessPoint.property(key).isValid()) {
                        accessPoint.setProperty(key, defaults[key]);
                    }
                }
            } else {
                qWarning() << "Creating IAP with result" << result << "failed";
            }
        }
    }
    return accessPoint;
}

InternetAccessPointFactory::InternetAccessPointFactory(QObject *parent)
    : QObject(parent),
      d_ptr(sharedPrivate)
{
    if (!d_ptr) {
        factoryCount = 1;
        sharedPrivate = new InternetAccessPointFactoryPrivate(0);
        d_ptr = sharedPrivate;
    } else {
        factoryCount++;
    }
}

InternetAccessPointFactoryPrivate::InternetAccessPointFactoryPrivate(QObject *parent)
    : QObject(parent),
      serviceWatcher(0)
{
    serviceHandler = new ServicedConnectionHandler;
    loadTypes();
}

void InternetAccessPointFactoryPrivate::loadTypes()
{
    QDir directory(PLUGIN_DIRECTORY);
    foreach (QString fileName, directory.entryList(QDir::Files)) {
        QPluginLoader loader(directory.absoluteFilePath(fileName));
        QObject *plugin = loader.instance();
        if (plugin) {
            InternetAccessPointTypeInterface *type = qobject_cast<InternetAccessPointTypeInterface *>(plugin);
            if (type) {
                addType(type);
            }
        } else {
            qWarning() << "Unable to load plugin " << fileName << ":" << loader.errorString();
        }
    }
}

QString InternetAccessPointFactory::dataImageName(const QList<QVariant> &data, int signalStrength) const
{
    ScanResult result(data);
    QString serviceType = result.serviceType();
    QString serviceId = result.serviceId();
    if (!serviceType.isEmpty() && !serviceId.isEmpty()) {
        return d_ptr->serviceHandler->iconName(serviceType, serviceId);
    }
    QList<InternetAccessPointTypeInterface *> types = !result.networkType().isEmpty()
        ? d_ptr->types.values(result.networkType())
        : QList<InternetAccessPointTypeInterface *>();
    if (types.isEmpty()) {
        qWarning("dataImageName(): No plugin to handle IAP type '%s'", result.networkType().toUtf8().constData());
        return QString("");
    }
    foreach (InternetAccessPointTypeInterface *type, types) {
        QString imageName = type->bearerImageName(data, signalStrength);
        if (imageName.length() > 0) {
            return imageName;
        }
    }
    qWarning("Plugins could not provide image bearer image name for data");
    return QString("");
}

void InternetAccessPointFactory::restoreBackup(const QString &id)
{
    ConnectivitySettings settings(ConnectivitySettings::Connection, id);
    QStringList keys = settings.getAllKeys();
    QString backupId = BACKUP_PREFIX + id;
    ConnectivitySettings backup(ConnectivitySettings::General, backupId);
    QStringList backupKeys = backup.getAllKeys();
    if (backupKeys.isEmpty()) {
        return;
    }
    // One pass only. The block order needs a loop here, its original form is not known.
    for (int pass = 0; pass < 1; pass++) {
        foreach (QString key, keys) {
            if (!backupKeys.contains(key)) {
                settings.set(key, QVariant());
            }
        }
    }
    foreach (QString key, backupKeys) {
        settings.set(key, backup.get(key));
    }
    settings.set("autoconnect", false);
}

void InternetAccessPointFactory::launchEditor(const InternetAccessPoint &accessPoint) const
{
    if (!accessPoint.isValid()) {
        return;
    }
    QDBusConnectionInterface *bus = QDBusConnection::sessionBus().interface();
    if (!bus->isServiceRegistered(InternetAccessPointFactoryPrivate::internetSettingsService)) {
        if (bus->isServiceRegistered(CONTROL_PANEL_SERVICE)) {
            bus->startService(CONTROL_PANEL_SERVICE);
        }
        QDBusInterface interface(QString(CONTROL_PANEL_SERVICE), QString("/"), QString(CONTROL_PANEL_INTERFACE), QDBusConnection::sessionBus());
        if (!d_ptr->serviceWatcher) {
            d_ptr->serviceWatcher = new QDBusServiceWatcher(InternetAccessPointFactoryPrivate::internetSettingsService,
                                                            QDBusConnection::sessionBus(),
                                                            QDBusServiceWatcher::WatchForOwnerChange);
            connect(d_ptr->serviceWatcher, SIGNAL(serviceRegistered(QString)),
                    d_ptr, SLOT(serviceRegistered(QString)));
        }
        QDBusReply<bool> reply = interface.call("appletPage", "Internet");
        if (!reply.isValid()) {
            qWarning("Unable to open Internet applet in System Settings: %s, %s",
                     reply.error().name().toUtf8().constData(), reply.error().message().toUtf8().constData());
            return;
        }
        d_ptr->pendingAccessPoint = accessPoint;
    } else {
        d_ptr->pendingAccessPoint = accessPoint;
        d_ptr->serviceRegistered(InternetAccessPointFactoryPrivate::internetSettingsService);
    }
}

void InternetAccessPointFactoryPrivate::serviceRegistered(const QString &serviceName)
{
    if (!(serviceName == internetSettingsService)) {
        return;
    }
    if (!pendingAccessPoint.isValid()) {
        return;
    }
    if (serviceWatcher) {
        serviceWatcher->deleteLater();
        serviceWatcher = 0;
    }
    QDBusInterface interface(internetSettingsService, QString("/internetsettings"), internetSettingsService,
                             QDBusConnection::sessionBus());
    if (!interface.isValid()) {
        qWarning("Internet settings interface not found!");
        pendingAccessPoint = InternetAccessPoint();
        return;
    }
    QDBusReply<void> reply = interface.call("launchEditor", pendingAccessPoint.id());
    if (!reply.isValid()) {
        qWarning("Unable to launch IAP editor in System Settings: %s, %s",
                 reply.error().name().toUtf8().constData(), reply.error().message().toUtf8().constData());
    }
    pendingAccessPoint = InternetAccessPoint();
}

void InternetAccessPointFactory::getAccessPoints(QList<InternetAccessPoint> &accessPoints)
{
    ConnectivitySettings settings(ConnectivitySettings::Connection);
    QStringList ids = settings.getAllIds();
    foreach (QString id, ids) {
        accessPoints.append(create(id));
    }
}

InternetAccessPoint InternetAccessPointFactory::create(const QString &id)
{
    InternetAccessPoint accessPoint;
    ConnectivitySettings settings(ConnectivitySettings::Connection, id);
    if (settings.get(ConnectionProperties::Type).isValid()) {
        accessPoint = InternetAccessPoint(id, 0, 0);
        d_ptr->registerNewInternetAccessPoint(&accessPoint);
    }
    return accessPoint;
}

void InternetAccessPointFactoryPrivate::registerNewInternetAccessPoint(InternetAccessPoint *accessPoint)
{
    if (!accessPoint || !accessPoint->isValid() || accessPoint->type().isEmpty()) {
        qWarning("Trying to register empty IAP");
        return;
    }
    QList<InternetAccessPointTypeInterface *> handlers = types.values(accessPoint->type());
    if (!handlers.isEmpty()) {
        foreach (InternetAccessPointTypeInterface *type, handlers) {
            if (type->initializeInternetAccessPoint(accessPoint)) {
                break;
            }
        }
    } else {
        qWarning("No plugin to intialize IAP type '%s'", accessPoint->type().toUtf8().data());
    }
}

QString InternetAccessPointFactory::dataSecurityImageName(const QList<QVariant> &data) const
{
    ScanResult result(data);
    QList<InternetAccessPointTypeInterface *> types = !result.networkType().isEmpty()
        ? d_ptr->types.values(result.networkType())
        : QList<InternetAccessPointTypeInterface *>();
    if (types.isEmpty()) {
        qWarning("dataImageName(): No plugin to handle IAP type '%s'", result.networkType().toUtf8().constData());
        return QString("");
    }
    foreach (InternetAccessPointTypeInterface *type, types) {
        QString imageName = type->securityImageName(data);
        if (imageName.length() > 0) {
            return imageName;
        }
    }
    return QString("");
}

bool InternetAccessPointFactory::configureForConnection(InternetAccessPoint *accessPoint) const
{
    QList<InternetAccessPointTypeInterface *> types = d_ptr->types.values(accessPoint->type());
    if (!types.isEmpty()) {
        foreach (InternetAccessPointTypeInterface *type, types) {
            if (type->configureForConnection(accessPoint)) {
                return true;
            }
        }
        return false;
    }
    qWarning("No plugin to configure IAP type '%s' for connection", accessPoint->type().toUtf8().constData());
    return true;
}

ScanResult InternetAccessPointFactory::filterScanResult(const ScanResult &result) const
{
    if (!result.serviceType().isEmpty() && !result.serviceId().isEmpty()) {
        return d_ptr->serviceHandler->filterScanResult(result);
    }
    QList<InternetAccessPointTypeInterface *> types = d_ptr->types.values(result.networkType());
    if (types.isEmpty()) {
        return result;
    }
    foreach (InternetAccessPointTypeInterface *type, types) {
        ScanResult filtered = type->filterScanResult(result);
        if (filtered.isValid()) {
            return filtered;
        }
    }
    return ScanResult();
}

bool InternetAccessPointFactory::isAutoconnectable(const ScanResult &result) const
{
    QList<InternetAccessPointTypeInterface *> types = d_ptr->types.values(result.networkType());
    if (types.isEmpty()) {
        return true;
    }
    foreach (InternetAccessPointTypeInterface *type, types) {
        return type->isAutoconnectable(result);
    }
    return true;
}

bool InternetAccessPointFactory::backupExists(const QString &id)
{
    QString backupId = BACKUP_PREFIX + id;
    ConnectivitySettings backup(ConnectivitySettings::General, backupId);
    return backup.getAllKeys().size() > 0;
}

void InternetAccessPointFactory::createBackup(const QString &id)
{
    ConnectivitySettings settings(ConnectivitySettings::Connection, id);
    QString backupId = BACKUP_PREFIX + id;
    ConnectivitySettings backup(ConnectivitySettings::General, backupId);
    QStringList keys = settings.getAllKeys();
    foreach (QString key, keys) {
        backup.set(key, settings.get(key));
    }
}

InternetAccessPointEditorInterface *InternetAccessPointFactory::editor(InternetAccessPoint *accessPoint) const
{
    QList<InternetAccessPointTypeInterface *> types = d_ptr->types.values(accessPoint->type());
    if (types.isEmpty()) {
        qWarning("No plugin to handle IAP type");
        return 0;
    }
    foreach (InternetAccessPointTypeInterface *type, types) {
        InternetAccessPointEditorInterface *editor = type->editor(accessPoint);
        if (editor) {
            return editor;
        }
    }
    return 0;
}

void InternetAccessPointFactory::addType(InternetAccessPointTypeInterface *type)
{
    d_ptr->addType(type);
}

void InternetAccessPointFactoryPrivate::addType(InternetAccessPointTypeInterface *type)
{
    QStringList names = type->types();
    foreach (QString name, names) {
        types.insertMulti(name, type);
    }
}

QList<InternetAccessPoint> InternetAccessPointFactory::defaultConnections() const
{
    QSet<InternetAccessPointTypeInterface *> types = d_ptr->types.values().toSet();
    QList<InternetAccessPoint> connections;
    foreach (InternetAccessPointTypeInterface *type, types) {
        connections += type->defaultConnections();
    }
    return connections;
}

InternetAccessPointFactory::~InternetAccessPointFactory()
{
    if (--factoryCount <= 0) {
        if (sharedPrivate) {
            delete sharedPrivate;
            sharedPrivate = 0;
        }
        factoryCount = 0;
    }
    d_ptr = 0;
}

InternetAccessPointFactoryPrivate::~InternetAccessPointFactoryPrivate()
{
    delete serviceWatcher;
    delete serviceHandler;
}

}
