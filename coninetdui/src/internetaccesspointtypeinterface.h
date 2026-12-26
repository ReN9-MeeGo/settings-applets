#ifndef INTERNETACCESSPOINTTYPEINTERFACE_H
#define INTERNETACCESSPOINTTYPEINTERFACE_H

#include <QList>
#include <QStringList>
#include <QVariant>
#include <QtPlugin>
#include "internetaccesspoint.h"
#include "scanresult.h"

namespace ConnUi {

class InternetAccessPointEditorInterface;

/// Implemented by the plugins in /usr/lib/conniaptype. The method names come from these plugins.
class InternetAccessPointTypeInterface
{
public:
    virtual QStringList types() const = 0;
    virtual QString securityImageName(const QList<QVariant> &data) const = 0;
    virtual QString bearerImageName(const QList<QVariant> &data, int signalStrength) const = 0;
    virtual ScanResult filterScanResult(const ScanResult &result) const = 0;
    virtual bool initializeInternetAccessPoint(InternetAccessPoint *accessPoint) = 0;
    virtual InternetAccessPoint createInternetAccessPoint(const QList<QVariant> &data) = 0;
    virtual QList<InternetAccessPoint> defaultConnections() const = 0;
    virtual InternetAccessPointEditorInterface *editor(InternetAccessPoint *accessPoint) = 0;
    virtual bool configureForConnection(InternetAccessPoint *) { return true; }
    virtual bool isAutoconnectable(const ScanResult &result) const = 0;
};

}

Q_DECLARE_INTERFACE(ConnUi::InternetAccessPointTypeInterface, "com.nokia.InternetAccessPointTypeInterface")

#endif
