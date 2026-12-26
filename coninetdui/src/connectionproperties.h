#ifndef CONNECTIONPROPERTIES_H
#define CONNECTIONPROPERTIES_H

#include <QString>

namespace ConnUi {

/// Setting names and values shared by the access point editors.
class ConnectionProperties
{
public:
    static const QString Type;
    static const QString Name;
    static const QString Ipv4AddressType;
    static const QString Ipv4Address;
    static const QString Ipv4Netmask;
    static const QString Ipv4Gateway;
    static const QString ProxyType;
    static const QString AutoProxyUrl;
    static const QString IgnoreProxies;

    static const QString Ipv4AutoAddressValue;
    static const QString Ipv4StaticAddressValue;

    static const QString NoProxyValue;
    static const QString ManualProxyValue;
    static const QString AutoProxyValue;
};

}

#endif
