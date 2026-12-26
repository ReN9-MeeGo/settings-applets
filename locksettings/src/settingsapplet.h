#ifndef SETTINGSAPPLET_H
#define SETTINGSAPPLET_H

#include <DcpAppletIf>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QVector>

class DcpBrief;
class DcpStylableWidget;
class MAction;
class RemotePluginInterface;

class SettingsApplet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~SettingsApplet();
    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int widgetId);
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<DcpStylableWidget> m_widget;    // 0xc
    QList<RemotePluginInterface *> m_plugins;    // 0x10
};

#endif
