#ifndef CERTIFICATESLISTWIDGET_H
#define CERTIFICATESLISTWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QModelIndex>
#include <QString>

class CertificateItem;
class MLayout;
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
    void index(CertificateItem *);    // ?
    void initWidget();    // ?
    void spinnerPolicy(MLayout *);    // ?
    void spinnerWidget();    // ?
    void addCert(QModelIndex);    // ?
    void removeCert(QModelIndex);    // ?
    void listPolicy(MLayout *);    // ?
    void emptyPolicy(MLayout *);    // ?
    void titleLabelWidget(bool);    // ?
    void emptyWidget();    // ?
    void separatorWidget(const QString &);    // ?
    void listWidget();    // ?
    void gotoPage(int);    // ?

private:
    // members: see notes
};

#endif
