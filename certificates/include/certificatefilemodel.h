#ifndef CERTIFICATEFILEMODEL_H
#define CERTIFICATEFILEMODEL_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <QAbstractListModel>
#include <QStringList>

class CertificateFileModel : public QAbstractListModel
{
    Q_OBJECT

public:
    CertificateFileModel();
    virtual ~CertificateFileModel();
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &index, int role) const;
    void populate(const QStringList &paths);

signals:
    void modelPopulated();

private:
    void *m_unknown[4];
};

#endif
