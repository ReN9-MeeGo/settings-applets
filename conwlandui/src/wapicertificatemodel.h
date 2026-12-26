#ifndef WAPICERTIFICATEMODEL_H
#define WAPICERTIFICATEMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QAbstractTableModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>

class QByteArray;
class QSslCertificate;

namespace ConnUi {

class WapiCertificateModel : public QAbstractTableModel    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(Filter filter READ filter WRITE setFilter)
    // moc: enum Column { Name = 0, Id = 1 }
    // moc: enum Filter { AllCertificates = 0, RootCertificates = 1, UserCertificates = 2 }

public:
    enum Filter { Filter_0 };    // values unknown

public:
    explicit WapiCertificateModel(QObject *);
    virtual ~WapiCertificateModel();
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;

public:
    void setUserCertificateFilter(const QByteArray &);
    void setFilter(WapiCertificateModel::Filter);
    Filter filter() const;

private:
    // members: see notes
};

class WapiCertificateModelPrivate    // sizeof 0x18
{

public:
    explicit WapiCertificateModelPrivate(WapiCertificateModel *);
    virtual ~WapiCertificateModelPrivate();

public:
    void filterCertificates();    // ?
    void constructId(const QSslCertificate &) const;    // ?
    void isIssuerForCertificate(const QSslCertificate &, const QSslCertificate &) const;    // ?

private:
    // members: see notes
};

}

#endif
