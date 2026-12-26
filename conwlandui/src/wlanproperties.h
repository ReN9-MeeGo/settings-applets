#ifndef WLANPROPERTIES_H
#define WLANPROPERTIES_H

#include <QString>

namespace ConnUi {

/// Names and values of the WLAN settings of an access point.
class WLANProperties
{
public:
    static const QString Name;
    static const QString Type;
    static const QString Ssid;
    static const QString Hidden;
    static const QString AutoConnect;
    static const QString Passphrase;
    static const QString WepKey1;
    static const QString WepKey2;
    static const QString WepKey3;
    static const QString WepKey4;
    static const QString EapWpaPassphrase;
    static const QString EapWpaKey;
    static const QString EapDefaultType;
    static const QString WepDefaultKeyIndex;
    static const QString Security;
    static const QString SecurityValueNone;
    static const QString SecurityValueWep;
    static const QString SecurityValueWpaPsk;
    static const QString SecurityValueWpaEap;
    static const QString SecurityValueWapiPsk;
    static const QString SecurityValueWapiCert;
    static const QString WapiKeyType;
    static const QString WpsMethod;
    static const QString WpsMethodValuePin;
    static const QString WpsMethodValuePushButton;
};

}

#endif
