#ifndef CERTIFICATEDETAILSDIALOG_H
#define CERTIFICATEDETAILSDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QModelIndex>

class CertificateItem;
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
    void certificateSelected(QModelIndex mi);
    void certificateSelected(CertificateItem *ci);

public:
    void certificateSelected(const QModelIndex &);    // ?
    void certificateSelected(CertificateItem *);    // ?

private:
    // members: see notes
};

#endif
