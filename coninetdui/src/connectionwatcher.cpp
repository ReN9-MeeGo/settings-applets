#include "connectionwatcher.h"
#include "connectionwatcher_p.h"

namespace ConnUi {

ConnectionWatcher::ConnectionWatcher(QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectionWatcherPrivate(this))
{
}

ConnectionWatcher::ConnectionWatcher(const InternetAccessPoint &iap, QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectionWatcherPrivate(this))
{
    d_ptr->iap = iap;
}

ConnectionWatcher::~ConnectionWatcher()
{
    d_ptr->q_ptr = 0;
}

InternetAccessPoint ConnectionWatcher::internetAccessPoint() const
{
    return d_ptr->iap;
}

void ConnectionWatcher::setInternetAccessPoint(const InternetAccessPoint &iap)
{
    d_ptr->iap = iap;
    d_ptr->sendStateRequest();
}

}
