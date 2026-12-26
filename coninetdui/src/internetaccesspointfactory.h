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

class ScanResult;

class InternetAccessPointFactory : public QObject
{
    Q_OBJECT

public:
    explicit InternetAccessPointFactory(QObject *);
    virtual ~InternetAccessPointFactory();

public:
    void create(const ScanResult &);    // ?
    void dataImageName(QList<QVariant> const &, int) const;    // ?
    void restoreBackup(const QString &);    // ?
    void launchEditor(const InternetAccessPoint &) const;    // ?
    void getAccessPoints(QList<InternetAccessPoint> &);    // ?
    void create(const QString &);    // ?
    void dataSecurityImageName(QList<QVariant> const &) const;    // ?
    void configureForConnection(InternetAccessPoint *) const;    // ?
    void filterScanResult(const ScanResult &) const;    // ?
    void isAutoconnectable(const ScanResult &) const;    // ?
    void backupExists(const QString &);    // ?
    void createBackup(const QString &);    // ?
    void editor(InternetAccessPoint *) const;    // ?
    void addType(InternetAccessPointTypeInterface *);    // ?
    void defaultConnections() const;    // ?

private:
    // members: see notes
};

}

#endif
