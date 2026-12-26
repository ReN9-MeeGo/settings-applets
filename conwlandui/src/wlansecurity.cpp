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
    const QVariantList &data = iap.data();
    if (data.size() > 4) {
        return securityFromNetworkAttrs(data.at(4).toUInt());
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
    capability &= WLANCOND_ENCRYPT_METHOD_MASK;
    if (capability == WLANCOND_WPA_EAP) {
        return WpaEap;
    } else if (capability == WLANCOND_WPA_PSK) {
        return WpaPsk;
    } else if (capability == WLANCOND_WEP) {
        return Wep;
    } else if (capability == WLANCOND_WAPI_PSK) {
        return WapiPsk;
    } else if (capability == WLANCOND_WAPI_CERT) {
        return WapiCertificate;
    }
    return None;
}

}
