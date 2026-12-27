#include "certificatemodel.h"
#include <aegis_certman.h>
#include <QList>
#include <QStringList>

namespace ConnUi {

static const char CERTIFICATE_DOMAIN[] = "wifi-user";

class CertificateModelPrivate
{
public:
    virtual ~CertificateModelPrivate() {}

    static int addCertToList(int number, X509 *cert, void *data);
    void loadCertificates();

    QStringList headers;
    QList<Certificate> certificates;
};

QVariant CertificateModel::headerData(int section, Qt::Orientation, int role) const
{
    if (role == Qt::DisplayRole && section < d_ptr->headers.size()) {
        return d_ptr->headers.at(section);
    }
    return QVariant();
}

void CertificateModelPrivate::loadCertificates()
{
    domain_handle domain;
    if (aegis_certman_open_domain(CERTIFICATE_DOMAIN, AEGIS_CERTMAN_DOMAIN_PRIVATE, &domain)) {
        qWarning("Error in opening certificate storage");
#ifdef NON_MATCHING
        return;
#endif
    }
    CertificateModelPrivate *d = this;
    aegis_certman_iterate_certs(domain, addCertToList, &d);
    aegis_certman_close_domain(domain);
}

int CertificateModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return d_ptr->certificates.size();
}

CertificateModel::~CertificateModel()
{
    delete d_ptr;
}

Certificate::~Certificate()
{
}

int CertificateModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return d_ptr->headers.size();
}

Certificate::Certificate(QString certName, QString certId)
    : name(certName),
      id(certId)
{
}

QVariant CertificateModel::data(const QModelIndex &index, int role) const
{
    int row = index.row();
    int column = index.column();
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (row >= d_ptr->certificates.size()) {
        return QVariant();
    }
    if (column < 0 || column >= d_ptr->headers.size()) {
        return QVariant();
    }
    Certificate certificate = d_ptr->certificates[row];
    if (column != 1) {
        return certificate.name;
    }
    return certificate.id;
}

Certificate &Certificate::operator=(const Certificate &other)
{
    name = other.name;
    id = other.id;
    return *this;
}

Certificate::Certificate(const Certificate &other)
    : name(other.name),
      id(other.id)
{
}

CertificateModel::CertificateModel(QObject *parent)
    : QAbstractTableModel(parent),
      d_ptr(new CertificateModelPrivate)
{
    d_ptr->headers.append("Certificate:Name");
    d_ptr->headers.append("Certificate:Id");
    d_ptr->certificates.append(Certificate(qtTrId("qtn_conn_none"), ""));
    d_ptr->loadCertificates();
}

bool Certificate::operator==(const Certificate &other) const
{
    return name == other.name && id == other.id;
}

int CertificateModelPrivate::addCertToList(int, X509 *cert, void *data)
{
    CertificateModelPrivate **d = static_cast<CertificateModelPrivate **>(data);
    aegis_key_id keyId;
    if (aegis_certman_get_key_id(cert, keyId) != 0) {
        return 0;
    }
    char id[41];
    if (aegis_certman_key_id_to_str(keyId, id, sizeof(id)) != 0) {
        qWarning("Unable to convert key ID to string!");
        return 0;
    }
    QString certId(id);
    char nickname[200];
    aegis_certman_get_nickname(cert, nickname, sizeof(nickname));
    QString certName(nickname);
    (*d)->certificates.append(Certificate(certName, certId));
    return 0;
}

}
