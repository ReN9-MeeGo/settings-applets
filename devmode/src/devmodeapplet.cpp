#include "devmodeapplet.h"
#include "devmodebrief.h"
#include "devmodemain.h"
#include <MAction>
#include <QtPlugin>

Q_EXPORT_PLUGIN2(devmodeapplet, DevModeApplet)

DcpWidget *DevModeApplet::constructWidget(int)
{
    return new DevModeMain;
}

QString DevModeApplet::title() const
{
    return qtTrId("qtn_devmode_appname");
}

QVector<MAction *> DevModeApplet::viewMenuItems()
{
    return QVector<MAction *>(0);
}

DcpBrief *DevModeApplet::constructBrief(int)
{
    return new DevModeBrief;
}

void DevModeApplet::init()
{
}
