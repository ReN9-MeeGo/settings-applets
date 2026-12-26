#ifndef CERTIFICATESLISTWIDGET_H
#define CERTIFICATESLISTWIDGET_H

#include <DcpStylableWidget>
#include <QModelIndex>
#include <QString>

class CertificateItem;
class CertificatesFilterModel;
class CertificatesList;
class CertificatesModel;
class MLabel;
class MLayout;
class MLinearLayoutPolicy;
class MProgressIndicator;
class MSeparator;
class QGraphicsWidget;

class CertificatesListWidget : public DcpStylableWidget    // sizeof 0x4c
{
    Q_OBJECT

public:
    explicit CertificatesListWidget(QGraphicsWidget *);
    virtual ~CertificatesListWidget();

signals:
    void certificateSelected(const QModelIndex &mi) const;
    void importNew() const;

public slots:
    void selectShowCertificates(int idx);
    void modelPopulated();

private slots:
    void listItemSelected(const QModelIndex &mi);

public:
    QModelIndex index(CertificateItem *);
    void initWidget();
    MLinearLayoutPolicy *spinnerPolicy(MLayout *);
    MProgressIndicator *spinnerWidget();
    void addCert(QModelIndex);
    void removeCert(QModelIndex);
    MLinearLayoutPolicy *listPolicy(MLayout *);
    MLinearLayoutPolicy *emptyPolicy(MLayout *);
    MLabel *titleLabelWidget(bool create = false);
    MLabel *emptyWidget();
    MSeparator *separatorWidget(const QString &);
    CertificatesList *listWidget();
    void gotoPage(int);

private:
    MLayout *m_layout;
    MLinearLayoutPolicy *m_spinnerPolicy;
    MLinearLayoutPolicy *m_listPolicy;
    MLinearLayoutPolicy *m_emptyPolicy;
    MLabel *m_title;
    void *m_unused;
    CertificatesModel *m_model;
    CertificatesFilterModel *m_filter;
    CertificatesList *m_list;
    int m_type;
    MProgressIndicator *m_spinner;
};

#endif
