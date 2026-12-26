#ifndef CONNECTIONPROCESS_H
#define CONNECTIONPROCESS_H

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
    void addInternetAccessPoint(const InternetAccessPoint &);

private:
    friend class ConnectionProcessPrivate;
    ConnectionProcessPrivate *d_ptr;
};

}

#endif
