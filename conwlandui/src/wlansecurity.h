#ifndef WLANSECURITY_H
#define WLANSECURITY_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>

namespace ConnUi {

class InternetAccessPoint;

class WlanSecurity
{

public:
    void securityFromIap(const InternetAccessPoint &);    // ?
    void securityFromString(const QString &);    // ?
    void securityFromNetworkAttrs(unsigned int);    // ?
    void securityFromNetworkCapability(unsigned int);    // ?

private:
    // members: see notes
};

}

#endif
