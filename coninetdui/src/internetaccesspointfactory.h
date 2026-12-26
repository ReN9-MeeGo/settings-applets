#ifndef INTERNETACCESSPOINTFACTORY_H
#define INTERNETACCESSPOINTFACTORY_H

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include "internetaccesspoint.h"

namespace ConnUi {

class InternetAccessPointEditorInterface;
class InternetAccessPointTypeInterface;
class ScanResult;

class InternetAccessPointFactoryPrivate;

class InternetAccessPointFactory : public QObject
{
    Q_OBJECT

public:
    explicit InternetAccessPointFactory(QObject *parent = 0);
    virtual ~InternetAccessPointFactory();

public:
    InternetAccessPoint create(const ScanResult &);
    QString dataImageName(const QList<QVariant> &, int) const;
    void restoreBackup(const QString &);
    void launchEditor(const InternetAccessPoint &) const;
    void getAccessPoints(QList<InternetAccessPoint> &);
    InternetAccessPoint create(const QString &);
    QString dataSecurityImageName(const QList<QVariant> &) const;
    bool configureForConnection(InternetAccessPoint *) const;
    ScanResult filterScanResult(const ScanResult &) const;
    bool isAutoconnectable(const ScanResult &) const;
    bool backupExists(const QString &);
    void createBackup(const QString &);
    InternetAccessPointEditorInterface *editor(InternetAccessPoint *) const;
    void addType(InternetAccessPointTypeInterface *);
    QList<InternetAccessPoint> defaultConnections() const;

private:
    InternetAccessPointFactoryPrivate *d_ptr;    // 0x8, shared by all factories
};

}

#endif
