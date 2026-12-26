#include "wlansecurity.h"
#include "wlanproperties.h"
#include <internetaccesspoint.h>
#include <QVariant>
#include <libicd-network-wlan-dev.h>

namespace ConnUi {

WlanSecurity::Security WlanSecurity::securityFromIap(const InternetAccessPoint &iap)
{
    QVariant security = iap.property("wlan_security");
    if (security.isValid()) {
        return securityFromString(security.toString());
    }
    if (iap.data().size() > 4) {
        return securityFromNetworkAttrs(iap.data().at(4).toUInt());
    }
    return None;
}

WlanSecurity::Security WlanSecurity::securityFromString(const QString &security)
{
    if (security == WLANProperties::SecurityValueWep) {
        return Wep;
    } else if (security == WLANProperties::SecurityValueWpaPsk) {
        return WpaPsk;
    } else if (security == WLANProperties::SecurityValueWpaEap) {
        return WpaEap;
    } else if (security == WLANProperties::SecurityValueWapiPsk) {
        return WapiPsk;
    } else if (security == WLANProperties::SecurityValueWapiCert) {
        return WapiCertificate;
    }
    return None;
}

WlanSecurity::Security WlanSecurity::securityFromNetworkAttrs(unsigned int attrs)
{
    dbus_uint32_t capability = 0;
    nwattr2cap(attrs, &capability);
    return securityFromNetworkCapability(capability);
}

WlanSecurity::Security WlanSecurity::securityFromNetworkCapability(unsigned int capability)
{
    switch (capability & WLANCOND_ENCRYPT_METHOD_MASK) {
    case WLANCOND_WPA_EAP:
        return WpaEap;
    case WLANCOND_WPA_PSK:
        return WpaPsk;
    case WLANCOND_WEP:
        return Wep;
    case WLANCOND_WAPI_PSK:
        return WapiPsk;
    case WLANCOND_WAPI_CERT:
        return WapiCertificate;
    default:
        return None;
    }
}

}
