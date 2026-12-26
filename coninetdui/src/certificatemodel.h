#ifndef CERTIFICATEMODEL_H
#define CERTIFICATEMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QAbstractTableModel>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>
#include <Qt>

struct x509_st;

namespace ConnUi {

class Certificate    // sizeof 0xc
{

public:
    Certificate(QString, QString);
    explicit Certificate(const Certificate &);
    virtual ~Certificate();

public:
    Certificate &operator=(const Certificate &);
    bool operator==(const Certificate &) const;

private:
    // members: see notes
};

class CertificateModelPrivate
{

public:
    virtual ~CertificateModelPrivate();

public:
    void addCertToList(int, x509_st *, void *);    // ?
    void loadCertificates();    // ?

private:
    // members: see notes
};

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
    // members: see notes
};

}

#endif
