#ifndef CERTIFICATEPURPOSES_H
#define CERTIFICATEPURPOSES_H

// The purposes that a certificate can be used for; the name is the domain without "-ca" or "-user".

struct CertificatePurpose {
    const char *title;
    const char *name;
    const char *useCredential;
    const char *addCredential;
};

static CertificatePurpose certificatePurposes[] = {
    { "qtn_certman_websites", "ssl",
      "aegis-certman-common-ca::CertUserSSLUse", "aegis-certman-common-ca::CertCASSLAdd" },
    { "qtn_certman_wifi", "wifi",
      "aegis-certman-common-ca::CertUserWifiUse", "aegis-certman-common-ca::CertCAWifiAdd" },
    { "qtn_certman_mailusers", "smime",
      "aegis-certman-common-ca::CertUserSMIMEUse", "aegis-certman-common-ca::CertCASMIMEAdd" },
    { "qtn_certman_softwaremakers", "codesign",
      "aegis-certman-common-ca::CertCACodeSignUse", "aegis-certman-common-ca::CertCACodeSignAdd" },
    { 0, 0, 0, 0 }
};

#endif
