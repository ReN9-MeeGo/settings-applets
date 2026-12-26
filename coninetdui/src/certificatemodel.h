#ifndef CERTIFICATEMODEL_H
#define CERTIFICATEMODEL_H

#include <QAbstractTableModel>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>
#include <Qt>

namespace ConnUi {

/// Name and key id of a certificate.
class Certificate    // sizeof 0xc
{

public:
    Certificate(QString, QString);
    Certificate(const Certificate &);
    virtual ~Certificate();

public:
    Certificate &operator=(const Certificate &);
    bool operator==(const Certificate &) const;

    QString name;
    QString id;
};

class CertificateModelPrivate;

class CertificateModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit CertificateModel(QObject *);
    virtual ~CertificateModel();
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;
    virtual QVariant headerData(int, Qt::Orientation, int) const;

private:
    CertificateModelPrivate *d_ptr;
};

}

#endif
