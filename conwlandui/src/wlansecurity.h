#ifndef WLANSECURITY_H
#define WLANSECURITY_H

#include <QString>

namespace ConnUi {

class InternetAccessPoint;

class WlanSecurity
{

public:
    enum Security {
        None = 1,
        Wep = 2,
        WpaPsk = 8,
        WpaEap = 0xfff0,
        WapiPsk = 0x10000,
        WapiCertificate = 0x20000
    };

    static Security securityFromIap(const InternetAccessPoint &);
    static Security securityFromString(const QString &);
    static Security securityFromNetworkAttrs(unsigned int);
    static Security securityFromNetworkCapability(unsigned int);
};

}

#endif
