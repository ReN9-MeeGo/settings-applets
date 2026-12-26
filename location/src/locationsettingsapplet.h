#ifndef LOCATIONSETTINGSAPPLET_H
#define LOCATIONSETTINGSAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpStylableWidget;
class LocationSettingsBrief;
class LocationSettingsWidget;
class MAction;

class LocationSettingsApplet : public QObject, public DcpAppletIf    // sizeof 0x18
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int widgetId);
    virtual LocationSettingsWidget *pageMain();
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

private slots:
    void activate();

private:
    QPointer<LocationSettingsWidget> m_mainWidget;    // 0xc, never set
    void *m_unused;                                   // 0x10, never set
    LocationSettingsBrief *m_brief;                   // 0x14
};

#endif
