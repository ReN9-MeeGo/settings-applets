#ifndef INTERNETACCESSPOINTFACTORY_P_H
#define INTERNETACCESSPOINTFACTORY_P_H

#include <QHash>
#include <QObject>
#include <QString>
#include "internetaccesspoint.h"

class QDBusServiceWatcher;

namespace ConnUi {

class InternetAccessPointTypeInterface;
class ServicedConnectionHandler;

class InternetAccessPointFactoryPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit InternetAccessPointFactoryPrivate(QObject *parent);
    virtual ~InternetAccessPointFactoryPrivate();

public slots:
    void serviceRegistered(const QString &serviceName);

public:
    void loadTypes();
    void registerNewInternetAccessPoint(InternetAccessPoint *accessPoint);
    void addType(InternetAccessPointTypeInterface *type);

    static const QString internetSettingsService;

    QHash<QString, InternetAccessPointTypeInterface *> types;    // 0x8
    ServicedConnectionHandler *serviceHandler;
    InternetAccessPoint pendingAccessPoint;    // 0x10, edited when the settings service comes up
    QDBusServiceWatcher *serviceWatcher;    // 0x1c
};

}

#endif
