#include "scanresult.h"
#include "internetaccesspoint.h"
#include "scanresult_p.h"

namespace ConnUi {

ScanResult &ScanResult::operator=(const ScanResult &other)
{
    *d_ptr = *other.d_ptr;
    return *this;
}

ScanResult::ScanResult(const ScanResult &other)
    : d_ptr(new ScanResultPrivate)
{
    *d_ptr = *other.d_ptr;
}

}

QDebug operator<<(QDebug dbg, const ConnUi::ScanResult &result)
{
    dbg << "ScanResult(" << result.networkType() << QString(result.id()) << result.name()
        << "autoconnect:" << result.isAutoConnect() << ")";
    return dbg;
}

namespace ConnUi {

ScanResult::ScanResult(const QList<QVariant> &configuration)
    : d_ptr(new ScanResultPrivate)
{
    d_ptr->setConfiguration(configuration, QString());
}

ScanResult::ScanResult(const InternetAccessPoint &iap)
    : d_ptr(new ScanResultPrivate)
{
    d_ptr->setConfiguration(iap.data(), iap.name());
    d_ptr->priority = iap.priority();
    if (!iap.isKnown()) {
        d_ptr->setUnknown(true);
    }
}

ScanResult::ScanResult()
    : d_ptr(new ScanResultPrivate)
{
}

ScanResult::~ScanResult()
{
    delete d_ptr;
}

bool ScanResult::operator==(const ScanResult &other) const
{
    return *d_ptr == *other.d_ptr;
}

bool ScanResult::operator<(const ScanResult &other) const
{
    return *d_ptr < *other.d_ptr;
}

QList<QVariant> ScanResult::configuration() const
{
    return d_ptr->configuration();
}

void ScanResult::setConfiguration(const QList<QVariant> &configuration, const QString &name)
{
    d_ptr->setConfiguration(configuration, name);
}

void ScanResult::updateFromScanResult(const ScanResult &other)
{
    d_ptr->updateFromScanResult(*other.d_ptr);
}

void ScanResult::setFound(bool found)
{
    d_ptr->setFound(found);
}

void ScanResult::setUnknown(bool unknown)
{
    d_ptr->setUnknown(unknown);
}

void ScanResult::expire()
{
    d_ptr->expire();
}

bool ScanResult::isSaved() const
{
    return d_ptr->isSaved();
}

bool ScanResult::isFound() const
{
    return d_ptr->isFound();
}

bool ScanResult::isAutoConnect() const
{
    return d_ptr->isAutoConnect();
}

bool ScanResult::isCellular() const
{
    return d_ptr->isCellular();
}

QString ScanResult::name() const
{
    return d_ptr->name();
}

QString ScanResult::serviceId() const
{
    return d_ptr->serviceId;
}

QString ScanResult::serviceType() const
{
    return d_ptr->serviceType;
}

int ScanResult::priority() const
{
    return d_ptr->priority;
}

int ScanResult::signalStrength() const
{
    return d_ptr->signalStrength;
}

QByteArray ScanResult::id() const
{
    return d_ptr->networkId;
}

QString ScanResult::networkType() const
{
    return d_ptr->networkType;
}

bool ScanResult::isValid() const
{
    return !d_ptr->networkId.isEmpty();
}

}
