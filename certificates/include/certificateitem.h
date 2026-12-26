#ifndef CERTIFICATEITEM_H
#define CERTIFICATEITEM_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <QStandardItem>
#include <QStringList>
#include <QMetaType>
#include <openssl/x509.h>

enum CertificateType { AllCertificates, RootCertificates, UserCertificates, ServerCertificates };

enum CertificateRole {
    CertificateItemRole = Qt::UserRole + 2,    // also CertificateFile
    ValidityRole = Qt::UserRole + 4,
    SortNameRole = Qt::UserRole + 5,
    KeyIdRole = Qt::UserRole + 6,
    RemovableRole = Qt::UserRole + 8
};

class CertificateItem : public QStandardItem
{
public:
    CertificateItem();
    virtual ~CertificateItem();
    virtual QVariant data(int role);

    QStringList id_strings();
    // 0 now valid, < 0 expired, > 0 not valid yet
    int check_time();
    int serialize(QByteArray &to);

    QString keyId() const { return m_keyId; }
    QStringList purposes() const { return m_purposes; }
    void setPurposes(const QStringList &purposes)
    {
        if (purposes.contains("common") || purposes.contains("common-ca")
            || purposes.contains("common-codesigning") || purposes.contains("common-codesigning-ca")
            || purposes.contains("server"))
            m_hidden = 0;
        else
            m_hidden = 1;
        m_purposes = purposes;
    }

    X509 *m_certificate;
    char m_unknown[20];
    QString m_keyId;
    QStringList m_purposes;
    int m_type;
    int m_hidden;    // 1 when none of the common purposes is set
    bool m_isRoot;
    bool m_hasPrivateKey;
    bool m_installed;
    int m_preference;
    int m_unknown2;
    EVP_PKEY *m_key;
};

Q_DECLARE_METATYPE(CertificateItem*)

#endif
