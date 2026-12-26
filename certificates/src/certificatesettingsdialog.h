#ifndef CERTIFICATESETTINGSDIALOG_H
#define CERTIFICATESETTINGSDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QList>
#include <QModelIndex>
#include <QStringList>

class CertificateItem;
class QGraphicsWidget;

class CertificateSettingsDialog : public DcpStylableWidget    // sizeof 0x28
{
    Q_OBJECT

public:
    explicit CertificateSettingsDialog(QGraphicsWidget *);
    virtual ~CertificateSettingsDialog();
    virtual bool back();

signals:
    void settingsChanged(CertificateItem *ci);
    void newSettings(QStringList, int);

public:
    void setCertificates(QList<QModelIndex> const &);

private:
    // members: see notes
};

#endif
