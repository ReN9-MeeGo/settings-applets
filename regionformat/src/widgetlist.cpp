#include "widgetlist.h"
#include <MGridLayoutPolicy>
#include <MLayout>
#include <MLinearLayoutPolicy>

WidgetList::WidgetList(QGraphicsWidget *parent) :
    MStylableWidget(parent)
{
    layout = new MLayout;
    portraitPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    landscapePolicy = new MGridLayoutPolicy(layout);
    layout->setLandscapePolicy(landscapePolicy);
    layout->setPortraitPolicy(portraitPolicy);
    landscapePolicy->setSpacing(0);
    portraitPolicy->setSpacing(0);
    setLayout(layout);
}

WidgetList::~WidgetList()
{
}

void WidgetList::addWidget(MWidget *widget)
{
    widget->setContentsMargins(0, 0, 0, 0);
    if (portraitPolicy->indexOf(widget) < 0) {
        int count = portraitPolicy->count();
        portraitPolicy->addItem(widget);
        landscapePolicy->addItem(widget, count / 2, count % 2);
    }
}

void WidgetList::removeWidget(MWidget *widget)
{
    if (portraitPolicy->indexOf(widget) >= 0) {
        portraitPolicy->removeItem(widget);
        landscapePolicy->removeItem(widget);
    }
}

void WidgetList::setLayoutMargins(qreal left, qreal top, qreal right, qreal bottom)
{
    layout->setContentsMargins(left, top, right, bottom);
}
