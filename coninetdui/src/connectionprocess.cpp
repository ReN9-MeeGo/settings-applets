#include "connectionprocess.h"
#include "connectionprocess_p.h"

namespace ConnUi {

ConnectionProcess::ConnectionProcess(QList<InternetAccessPoint> const &iaps, QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectionProcessPrivate(this, iaps))
{
}

ConnectionProcess::ConnectionProcess(QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectionProcessPrivate(this, InternetAccessPoint()))
{
}

ConnectionProcess::ConnectionProcess(const InternetAccessPoint &iap, QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectionProcessPrivate(this, iap))
{
}

void ConnectionProcess::addInternetAccessPoint(const InternetAccessPoint &iap)
{
    d_ptr->appendIap(iap);
}

ConnectionProcess::~ConnectionProcess()
{
    delete d_ptr;
}

void ConnectionProcess::start()
{
    d_ptr->connect();
}

}
