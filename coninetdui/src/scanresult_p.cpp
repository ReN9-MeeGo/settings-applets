#include "scanresult_p.h"
#include "connectivitysettings.h"
#include <icd/network_api_defines.h>
#include <libicd-network-wlan-dev.h>

namespace ConnUi {



const QString ScanResultPrivate::NETWORK_TYPE_HIDDEN("WLAN_HIDDEN");

void ScanResultPrivate::updateFromScanResult(const ScanResultPrivate &other)
{
    if ((other.networkAttributes & ICD_NW_ATTR_LOCALMASK) != 0) {
        networkAttributes = other.networkAttributes;
    }
    networkAttributes = (networkAttributes & ICD_NW_ATTR_LOCALMASK) | (other.networkAttributes & ~ICD_NW_ATTR_LOCALMASK);
    if (!other.serviceName.isEmpty()) {
        serviceName = other.serviceName;
    }
    if (!other.networkName.isEmpty()) {
        networkName = other.networkName;
    }
    if (other.servicePriority != 0) {
        servicePriority = other.servicePriority;
    }
    if (other.networkPriority != 0) {
        networkPriority = other.networkPriority;
    }
    unknown = other.unknown;
    if (other.signalStrength > 0) {
        signalStrength = other.signalStrength;
    }
    updateAutoConnectFromSettings();
    found |= other.found;
}

bool ScanResultPrivate::operator==(const ScanResultPrivate &other) const
{
    if (isSaved() && other.isSaved()) {
        return networkIdMatches(other.networkId);
    }

    uint otherAttributes = other.networkAttributes & ICD_NW_ATTR_LOCALMASK;
    uint attributes = networkAttributes & ICD_NW_ATTR_LOCALMASK;
    if (networkType == "WLAN_INFRA") {
        otherAttributes &= ~NWATTR_WPS_MASK;
        attributes &= ~NWATTR_WPS_MASK;
    }
    if (otherAttributes != 0 && attributes != 0 && otherAttributes != attributes) {
        return false;
    }

    return other.serviceAttributes == serviceAttributes
        && other.networkType == networkType
        && other.serviceType == serviceType
        && other.serviceId == serviceId
        && networkIdMatches(other.networkId);
}

void ScanResultPrivate::updateFromSignalArguments(const QList<QVariant> &args)
{
    serviceType = args.at(2).toString();
    serviceAttributes = args.at(4).toUInt();
    serviceId = args.at(5).toString();
    networkType = args.at(7).toString();
    networkAttributes = args.at(9).toUInt();
    networkId = args.at(10).toByteArray();
    servicePriority = args.at(6).toInt();
    networkPriority = args.at(11).toInt();
    serviceName = args.at(3).toString();
    networkName = args.at(8).toString();
    signalStrength = args.at(12).toInt();
    updateAutoConnectFromSettings();
    setFound(true);
}

void ScanResultPrivate::setConfiguration(const QList<QVariant> &configuration, const QString &name)
{
    if (configuration.size() > 6 && name.isEmpty()) {
        updateFromSignalArguments(configuration);
        return;
    }
    if (configuration.size() < 6) {
        qWarning("Configuration size is less than 6");
        return;
    }

    serviceType = configuration.at(0).toString();
    serviceAttributes = configuration.at(1).toUInt();
    serviceId = configuration.at(2).toString();
    networkType = configuration.at(3).toString();
    networkAttributes = configuration.at(4).toUInt();
    networkId = configuration.at(5).toByteArray();

    if (networkType == NETWORK_TYPE_HIDDEN) {
        signalStrength = 1;
        found = true;
        networkPriority = -1;
    }
    if (!name.isEmpty()) {
        if (!serviceName.isEmpty()) {
            serviceName = name;
        } else {
            networkName = name;
        }
    }
}

bool ScanResultPrivate::networkIdMatches(const QByteArray &id) const
{
    // some modules count the terminating zero
    return id == networkId
        || id + '\0' == networkId
        || id == networkId + '\0';
}

QList<QVariant> ScanResultPrivate::configuration() const
{
    QList<QVariant> configuration;
    configuration.append(serviceType);
    configuration.append(serviceAttributes);
    configuration.append(serviceId);
    configuration.append(networkType);
    configuration.append(networkAttributes);
    configuration.append(networkId);
    return configuration;
}

ScanResultPrivate::ScanResultPrivate()
    : networkType(""),
      networkId(""),
      serviceType(""),
      serviceId(""),
      signalStrength(0),
      priority(0),
      serviceAttributes(0),
      networkAttributes(0),
      serviceName(""),
      networkName(""),
      servicePriority(0),
      networkPriority(0),
      found(false),
      unknown(false)
{
}

ScanResultPrivate::~ScanResultPrivate()
{
}

bool ScanResultPrivate::operator<(const ScanResultPrivate &other) const
{
    if (isCellular() && !other.isCellular()) {
        return true;
    }
    if (!isCellular() && other.isCellular()) {
        return false;
    }
    if (networkType == NETWORK_TYPE_HIDDEN && other.networkType != NETWORK_TYPE_HIDDEN) {
        return false;
    }
    if (networkType != NETWORK_TYPE_HIDDEN && other.networkType == NETWORK_TYPE_HIDDEN) {
        return true;
    }
    if (servicePriority != other.servicePriority) {
        return servicePriority > other.servicePriority;
    }
    return name().localeAwareCompare(other.name()) < 0;
}

QString ScanResultPrivate::name() const
{
    if (!serviceName.isEmpty()) {
        return serviceName;
    }
    if (!networkName.isEmpty()) {
        return networkName;
    }
    return QString::fromUtf8(networkId);
}

void ScanResultPrivate::updateAutoConnectFromSettings()
{
    if (!networkId.isEmpty() && (networkAttributes & ICD_NW_ATTR_IAPNAME)) {
        ConnectivitySettings settings(ConnectivitySettings::Connection, QString(networkId));
        if (settings.get("autoconnect").toBool()) {
            networkAttributes |= ICD_NW_ATTR_AUTOCONNECT;
        } else {
            networkAttributes &= ~ICD_NW_ATTR_AUTOCONNECT;
        }
    }
}

void ScanResultPrivate::setFound(bool isFound)
{
    found = isFound;
}

bool ScanResultPrivate::isCellular() const
{
    return networkType.startsWith("GPRS");
}

void ScanResultPrivate::setUnknown(bool isUnknown)
{
    unknown = isUnknown;
}

void ScanResultPrivate::expire()
{
    signalStrength = 0;
}

bool ScanResultPrivate::isSaved() const
{
    return unknown ? false : networkAttributes & ICD_NW_ATTR_IAPNAME;
}

bool ScanResultPrivate::isFound() const
{
    return found;
}

bool ScanResultPrivate::isAutoConnect() const
{
    bool autoConnect = networkAttributes & ICD_NW_ATTR_AUTOCONNECT;
    if (serviceType.isEmpty()) {
        autoConnect = isSaved() ? autoConnect : false;
    }
    return autoConnect;
}

}
