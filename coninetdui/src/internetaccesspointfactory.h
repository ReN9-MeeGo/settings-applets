#ifndef INTERNETACCESSPOINTFACTORY_H
#define INTERNETACCESSPOINTFACTORY_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include <QVariant>
#include "internetaccesspoint.h"

class InternetAccessPointTypeInterface;

namespace ConnUi {

class InternetAccessPointEditorInterface;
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
    void dataImageName(QList<QVariant> const &, int) const;    // ?
    void restoreBackup(const QString &);    // ?
    void launchEditor(const InternetAccessPoint &) const;    // ?
    void getAccessPoints(QList<InternetAccessPoint> &);    // ?
    InternetAccessPoint create(const QString &);
    void dataSecurityImageName(QList<QVariant> const &) const;    // ?
    void configureForConnection(InternetAccessPoint *) const;    // ?
    ScanResult filterScanResult(const ScanResult &) const;
    bool isAutoconnectable(const ScanResult &) const;
    void backupExists(const QString &);    // ?
    void createBackup(const QString &);    // ?
    InternetAccessPointEditorInterface *editor(InternetAccessPoint *) const;
    void addType(InternetAccessPointTypeInterface *);    // ?
    QList<InternetAccessPoint> defaultConnections() const;

private:
    InternetAccessPointFactoryPrivate *d_ptr;
};

}

#endif
