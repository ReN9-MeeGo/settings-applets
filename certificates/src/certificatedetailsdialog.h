#ifndef CERTIFICATEDETAILSDIALOG_H
#define CERTIFICATEDETAILSDIALOG_H

#include <DcpStylableWidget>
#include <QModelIndex>

class CertificateDetailsWidget;
class CertificateItem;
class QGraphicsLinearLayout;
class QGraphicsWidget;

class CertificateDetailsDialog : public DcpStylableWidget    // sizeof 0x34
{
    Q_OBJECT

public:
    CertificateDetailsDialog(unsigned int, QGraphicsWidget *);
    virtual ~CertificateDetailsDialog();
    virtual bool back();

signals:
    void detailsDone();
    void certificateItemSelected(CertificateItem *ci);

public slots:
    void certificateDeleted();
    void certificateSelected(const QModelIndex &mi);
    void certificateSelected(CertificateItem *ci);


private:
    QGraphicsLinearLayout *m_layout;
    CertificateDetailsWidget *m_widget;
    QList<CertificateItem *> m_items;
    int m_unused;
    unsigned int m_depth;
};

#endif
