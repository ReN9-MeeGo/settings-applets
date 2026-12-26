#ifndef CERTIFICATESFILTERMODEL_H
#define CERTIFICATESFILTERMODEL_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <QSortFilterProxyModel>

#include "certificateitem.h"

class CertificatesFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:
    explicit CertificatesFilterModel(QObject *parent = 0);
    virtual ~CertificatesFilterModel();
    void selectCertificates(CertificateType type);

protected:
    virtual bool filterAcceptsRow(int row, const QModelIndex &parent) const;
    virtual bool filterAcceptsColumn(int column, const QModelIndex &parent) const;

private:
    CertificateType m_type;
};

#endif
