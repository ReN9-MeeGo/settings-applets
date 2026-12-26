#ifndef CERTIFICATESAPPLET_H
#define CERTIFICATESAPPLET_H

#include <DcpAppletIf>
#include <QList>
#include <QModelIndex>
#include <QModelIndexList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>

class CertificateDetailsDialog;
class CertificateFileListDialog;
class CertificateInstallDialog;
class CertificateItem;
class CertificateSettingsDialog;
class CertificatesListWidget;
class DcpBrief;
class DcpStylableWidget;
class MAction;

class CertificatesApplet : public QObject, public DcpAppletIf    // sizeof 0x4c
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    CertificatesApplet();
    virtual ~CertificatesApplet();
    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int page);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

public slots:
    void saveSelection(const QModelIndex &mi);
    void saveSelection(const QModelIndexList &mil);
    void saveSelection(CertificateItem *ci);
    void settingsChanged(QStringList purposes, int idx);
    bool preferenceChanged(CertificateItem *ci, int idx);
    void mainWidgetExited();
    void deleteCertificate();
    void changePassword();
    void openSettingsPage();
    void openFileListPage();
    void popSelection();

private:
    int m_page;
    CertificatesListWidget *m_mainWidget;
    CertificateFileListDialog *m_fileListDialog;
    CertificateInstallDialog *m_installDialog;
    CertificateDetailsDialog *m_detailsDialog;
    CertificateSettingsDialog *m_settingsDialog;
    QModelIndex m_selected;
    QModelIndexList m_settingsList;
    QModelIndexList m_path;    // from the first details page to the current one
    QVector<MAction *> m_mainMenu;
    QVector<MAction *> m_keyMenu;
    QVector<MAction *> m_certificateMenu;
    unsigned int m_depth;
};

#endif
