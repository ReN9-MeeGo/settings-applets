#ifndef CERTIFICATESAPPLET_H
#define CERTIFICATESAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QList>
#include <QModelIndex>
#include <QModelIndexList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>

class CertificateItem;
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
    virtual DcpStylableWidget *constructStylableWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

public slots:
    void saveSelection(QModelIndex mi);
    void saveSelection(QModelIndexList mil);
    void saveSelection(CertificateItem *ci);
    void settingsChanged(QStringList purposes, int idx);
    bool preferenceChanged(CertificateItem *ci, int idx);
    void mainWidgetExited();
    void deleteCertificate();
    void changePassword();
    void openSettingsPage();
    void openFileListPage();
    void popSelection();

public:
    void saveSelection(QList<QModelIndex> const &);    // ?
    void saveSelection(CertificateItem *);    // ?
    void saveSelection(const QModelIndex &);    // ?

private:
    // members: see notes
};

#endif
