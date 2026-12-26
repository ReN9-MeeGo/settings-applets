#ifndef WAPICERTIFICATEMODEL_H
#define WAPICERTIFICATEMODEL_H

#include <QAbstractTableModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>

class QByteArray;
class QSslCertificate;

namespace ConnUi {

class WapiCertificateModelPrivate;

/// Certificates of the WAPI directory; row 0 is "none".
class WapiCertificateModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(Filter filter READ filter WRITE setFilter)
    Q_ENUMS(Column)
    Q_ENUMS(Filter)

public:
    enum Column { Name = 0, Id = 1 };
    enum Filter { AllCertificates = 0, RootCertificates = 1, UserCertificates = 2 };

public:
    explicit WapiCertificateModel(QObject *parent = 0);
    virtual ~WapiCertificateModel();
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

public:
    void setUserCertificateFilter(const QByteArray &);
    void setFilter(WapiCertificateModel::Filter);
    Filter filter() const;

private:
    Q_DISABLE_COPY(WapiCertificateModel)
    WapiCertificateModelPrivate *d_ptr;    // 0x8

    friend class WapiCertificateModelPrivate;
};

}

#endif
