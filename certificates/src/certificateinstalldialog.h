#ifndef CERTIFICATEINSTALLDIALOG_H
#define CERTIFICATEINSTALLDIALOG_H

#include <DcpStylableWidget>
#include <QModelIndex>

class CertificateFileWidget;
class CertificateItem;
class QGraphicsLinearLayout;
class QGraphicsWidget;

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
    QModelIndex index(CertificateItem *);

private:
    CertificateFileWidget *m_widget;
    QGraphicsLinearLayout *m_layout;
};

#endif
