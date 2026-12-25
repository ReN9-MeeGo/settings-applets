#ifndef EVENTFEEDUPDATEAPPLET_H
#define EVENTFEEDUPDATEAPPLET_H

#include <QObject>
#include <QVector>
#include <DcpAppletIf>

class DcpWidget;
class DcpBrief;
class MAction;

//! Settings applet for the update interval of the events feed. It only has a brief, a combo box.
class EventFeedUpdateApplet : public QObject, public DcpAppletIf // sizeof 0xc
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);
};

#endif
