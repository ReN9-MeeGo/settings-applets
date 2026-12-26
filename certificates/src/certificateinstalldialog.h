#ifndef CERTIFICATEINSTALLDIALOG_H
#define CERTIFICATEINSTALLDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QModelIndex>

class CertificateItem;
class QGraphicsWidget;
class QModelIndexList;

class CertificateInstallDialog : public DcpStylableWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit CertificateInstallDialog(QGraphicsWidget *);
    virtual ~CertificateInstallDialog();

signals:
    void certificateSelected(const QModelIndex &mi);
    void installCertificates(const QModelIndexList &mil);

public slots:
    void openSettingsPage(const QModelIndexList &mil);
    void operationCancelled();
    bool certificateFileSelected(const QModelIndex &mi);
    void openDetailsPage(const QModelIndex &mi);

public:
    void index(CertificateItem *);    // ?

private:
    // members: see notes
};

#endif
