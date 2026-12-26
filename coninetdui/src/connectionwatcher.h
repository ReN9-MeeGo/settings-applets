#ifndef CONNECTIONWATCHER_H
#define CONNECTIONWATCHER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "internetaccesspoint.h"
#include <QObject>

namespace ConnUi {

class InternetAccessPoint;

class ConnectionWatcherPrivate;

class ConnectionWatcher : public QObject    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(InternetAccessPoint internetAccessPoint READ internetAccessPoint WRITE setInternetAccessPoint)

public:
    ConnectionWatcher(const InternetAccessPoint &iap, QObject *parent = 0);
    explicit ConnectionWatcher(QObject *);
    virtual ~ConnectionWatcher();

signals:
    void connecting(const InternetAccessPoint &);
    void connected(const InternetAccessPoint &);
    void disconnecting(const InternetAccessPoint &);
    void disconnected(const InternetAccessPoint &);

public:
    InternetAccessPoint internetAccessPoint() const;
    void setInternetAccessPoint(const InternetAccessPoint &);

private:
    ConnectionWatcherPrivate *d_ptr;
};

}

#endif
