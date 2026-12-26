#include "wapicertificatemodel.h"
#include <openssl/x509.h>
#include <QDir>
#include <QFile>
#include <QSslCertificate>
#include <stdlib.h>

namespace ConnUi {

class WapiCertificateModelPrivate
{
public:
    explicit WapiCertificateModelPrivate(WapiCertificateModel *q);
    virtual ~WapiCertificateModelPrivate();

    void filterCertificates();
    QByteArray constructId(const QSslCertificate &certificate) const;
    bool isIssuerForCertificate(const QSslCertificate &issuer, const QSslCertificate &certificate) const;

    static const QString certificateDirectoryName;

    WapiCertificateModel *q_ptr;
    WapiCertificateModel::Filter filter;
    QList<QSslCertificate> allCertificates;
    QList<QSslCertificate> certificates;
    QSslCertificate *userCertificate;
};

const QString WapiCertificateModelPrivate::certificateDirectoryName("/home/user/MyDocs/wapi");

WapiCertificateModel::WapiCertificateModel(QObject *parent)
    : QAbstractTableModel(parent),
      d_ptr(new WapiCertificateModelPrivate(this))
{
}

void WapiCertificateModel::setUserCertificateFilter(const QByteArray &id)
{
    WapiCertificateModelPrivate *d = d_ptr;
    if (d->userCertificate) {
        delete d->userCertificate;
        d->userCertificate = 0;
    }
    foreach (const QSslCertificate &certificate, d->allCertificates) {
        if (d->constructId(certificate) == id) {
            d->userCertificate = new QSslCertificate(certificate);
            break;
        }
    }
    d->filterCertificates();
}

WapiCertificateModelPrivate::WapiCertificateModelPrivate(WapiCertificateModel *q)
    : q_ptr(q),
      filter(WapiCertificateModel::AllCertificates),
      userCertificate(0)
{
    QDir directory(certificateDirectoryName);
    foreach (const QFileInfo &info, directory.entryInfoList()) {
        QFile file(info.absoluteFilePath());
        file.open(QIODevice::ReadOnly);
        allCertificates.append(QSslCertificate::fromDevice(&file));
        file.close();
    }
    filterCertificates();
}

void WapiCertificateModel::setFilter(WapiCertificateModel::Filter filter)
{
    d_ptr->filter = filter;
    d_ptr->filterCertificates();
}

void WapiCertificateModelPrivate::filterCertificates()
{
    if (!certificates.isEmpty()) {
        q_ptr->beginRemoveRows(QModelIndex(), 0, certificates.size() - 1);
        certificates.clear();
        q_ptr->endRemoveRows();
    }
    foreach (QSslCertificate certificate, allCertificates) {
        switch (filter) {
        case WapiCertificateModel::AllCertificates:
            certificates.append(certificate);
            break;
        case WapiCertificateModel::RootCertificates:
            if (isIssuerForCertificate(certificate, certificate)) {
                q_ptr->beginInsertRows(QModelIndex(), q_ptr->rowCount(QModelIndex()), q_ptr->rowCount(QModelIndex()));
                certificates.append(certificate);
                q_ptr->endInsertRows();
            }
            break;
        case WapiCertificateModel::UserCertificates:
            if (userCertificate && !isIssuerForCertificate(certificate, certificate)
                && !(certificate == *userCertificate) && isIssuerForCertificate(*userCertificate, certificate)) {
                q_ptr->beginInsertRows(QModelIndex(), q_ptr->rowCount(QModelIndex()), q_ptr->rowCount(QModelIndex()));
                certificates.append(certificate);
                q_ptr->endInsertRows();
            }
            break;
        }
    }
}

QVariant WapiCertificateModel::data(const QModelIndex &index, int role) const
{
    WapiCertificateModelPrivate *d = d_ptr;
    if (role != Qt::DisplayRole || index.parent().isValid() || index.row() > d->certificates.size()) {
        return QVariant();
    }
    if (index.row() == 0) {
        return index.column() == Name ? qtTrId("qtn_conn_none") : QVariant();
    }
    QSslCertificate certificate = d->certificates.at(index.row() - 1);
    switch (index.column()) {
    case Name:
        return certificate.subjectInfo(QSslCertificate::CommonName);
    case Id:
        return d->constructId(certificate);
    default:
        return QVariant();
    }
}

QByteArray WapiCertificateModelPrivate::constructId(const QSslCertificate &certificate) const
{
    X509 *handle = reinterpret_cast<X509 *>(certificate.handle());
    X509_NAME *subject = X509_get_subject_name(handle);
    X509_NAME *issuer = X509_get_issuer_name(handle);
    unsigned char *subjectData = 0;
    unsigned char *issuerData = 0;
    int subjectLength = i2d_X509_NAME(subject, &subjectData);
    if (subjectLength < 0) {
        qWarning("WapiCertificateModel: Can't decode subject name for certificate");
        return QByteArray();
    }
    int issuerLength = i2d_X509_NAME(issuer, &issuerData);
    if (issuerLength < 0) {
        qWarning("WapiCertificateModel: Can't decode issuer name for certificate");
        return QByteArray();
    }

    QByteArray id;
    id.append(reinterpret_cast<char *>(subjectData), subjectLength);
    id.append(reinterpret_cast<char *>(issuerData), issuerLength);
    long number = certificate.serialNumber().toLong();
    QByteArray serial = QByteArray::fromHex(QString::number(qlonglong(number), 16).toAscii());
    id.append(char(2));
    id.append(char(serial.size()));
    id.append(serial);
    free(subjectData);
    free(issuerData);
    return id;
}

// True when all name fields of the issuer are in the issuer part of the certificate.
bool WapiCertificateModelPrivate::isIssuerForCertificate(const QSslCertificate &issuer, const QSslCertificate &certificate) const
{
    QList<QSslCertificate::SubjectInfo> fields;
    fields << QSslCertificate::Organization << QSslCertificate::CommonName << QSslCertificate::LocalityName
           << QSslCertificate::OrganizationalUnitName << QSslCertificate::CountryName << QSslCertificate::StateOrProvinceName;
    foreach (QSslCertificate::SubjectInfo field, fields) {
        if (issuer.subjectInfo(field) != certificate.issuerInfo(field)) {
            return false;
        }
    }
    return true;
}

WapiCertificateModel::~WapiCertificateModel()
{
    delete d_ptr;
    d_ptr = 0;
}

WapiCertificateModelPrivate::~WapiCertificateModelPrivate()
{
    if (userCertificate) {
        delete userCertificate;
        userCertificate = 0;
    }
}

WapiCertificateModel::Filter WapiCertificateModel::filter() const
{
    return d_ptr->filter;
}

int WapiCertificateModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return 2;
}

int WapiCertificateModel::rowCount(const QModelIndex &parent) const
{
    WapiCertificateModelPrivate *d = d_ptr;
    if (parent.isValid()) {
        return 0;
    }
    return d->certificates.size() + 1;
}

}
