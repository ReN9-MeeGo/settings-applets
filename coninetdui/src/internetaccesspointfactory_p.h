#ifndef INTERNETACCESSPOINTFACTORY_P_H
#define INTERNETACCESSPOINTFACTORY_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class InternetAccessPointTypeInterface;

namespace ConnUi {

class InternetAccessPoint;

class InternetAccessPointFactoryPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit InternetAccessPointFactoryPrivate(QObject *);
    virtual ~InternetAccessPointFactoryPrivate();

public slots:
    void serviceRegistered(const QString &serviceName);

public:
    void loadTypes();    // ?
    void registerNewInternetAccessPoint(InternetAccessPoint *);    // ?
    void addType(InternetAccessPointTypeInterface *);    // ?

private:
    // members: see notes
};

}

#endif
