#ifndef CONNECTIONPROCESS_H
#define CONNECTIONPROCESS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QObject>
#include <QString>
#include "internetaccesspoint.h"

namespace ConnUi {

class ConnectionProcessPrivate;

class ConnectionProcess : public QObject
{
    Q_OBJECT

public:
    ConnectionProcess(const InternetAccessPoint &iap, QObject *parent = 0);
    explicit ConnectionProcess(QObject *);
    ConnectionProcess(QList<InternetAccessPoint> const &, QObject *);
    virtual ~ConnectionProcess();

signals:
    void finished();
    void error(const QString &);

public slots:
    void start();

public:
    void addInternetAccessPoint(const InternetAccessPoint &);    // ?

private:
    ConnectionProcessPrivate *d_ptr;
};

}

#endif
