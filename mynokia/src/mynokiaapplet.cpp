#include "mynokiaapplet.h"
#include "mynokiawidget.h"
#include <MAction>

Q_EXPORT_PLUGIN2(mynokiaapplet, MyNokiaApplet)

MyNokiaApplet::MyNokiaApplet()
{
}

MyNokiaApplet::~MyNokiaApplet()
{
}

DcpWidget *MyNokiaApplet::constructWidget(int)
{
    if (!widget) {
        widget = new MyNokiaWidget;
    }
    return widget;
}

QString MyNokiaApplet::title() const
{
    return qtTrId("qtn_myno_title");
}

void MyNokiaApplet::init()
{
}

QVector<MAction *> MyNokiaApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

DcpBrief *MyNokiaApplet::constructBrief(int)
{
    return 0;
}
