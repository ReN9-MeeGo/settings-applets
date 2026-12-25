#include "eventfeedupdateapplet.h"
#include "eventfeedupdatebrief.h"
#include <MAction>

Q_EXPORT_PLUGIN2(eventfeedupdateapplet, EventFeedUpdateApplet)

void EventFeedUpdateApplet::init()
{
}

DcpWidget *EventFeedUpdateApplet::constructWidget(int)
{
    return NULL;
}

DcpBrief *EventFeedUpdateApplet::constructBrief(int)
{
    return new EventFeedUpdateBrief();
}

QVector<MAction *> EventFeedUpdateApplet::viewMenuItems()
{
    return QVector<MAction *>(0);
}
