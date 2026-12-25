#include "mynokiaapplet.h"
#include "mynokiawidget.h"
#include <MAction>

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

DcpBrief *MyNokiaApplet::constructBrief(int)
{
    return 0;
}

QVector<MAction *> MyNokiaApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

void MyNokiaApplet::init()
{
}

Q_EXPORT_PLUGIN2(mynokiaapplet, MyNokiaApplet)
