#ifndef CERTIFICATESMODEL_H
#define CERTIFICATESMODEL_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <QAbstractListModel>

class CertificateItem;

class CertificatesModel : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit CertificatesModel(QObject *parent = 0);
    virtual ~CertificatesModel();
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &index, int role) const;
    virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());
    void populate();
    void populate(CertificateItem *item);

signals:
    void modelPopulated();

private:
    void *m_unknown[4];
};

#endif
