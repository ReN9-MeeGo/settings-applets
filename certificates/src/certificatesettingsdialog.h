#ifndef CERTIFICATESETTINGSDIALOG_H
#define CERTIFICATESETTINGSDIALOG_H

#include <DcpStylableWidget>
#include <QList>
#include <QModelIndex>
#include <QStringList>

class CertificateItem;
class CertificateSettingsWidget;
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
    CertificateSettingsWidget *m_widget;
    QList<CertificateItem *> m_items;
};

#endif
