#include "displaylangitem.h"
#include <MLabel>

DisplayLangItem::DisplayLangItem(QGraphicsItem *parent) :
    MBasicListItem(MBasicListItem::SingleTitle, parent)
{
    setStyleName("CommonPanelInverted");
}

DisplayLangItem::~DisplayLangItem()
{
}

QGraphicsLayout *DisplayLangItem::createLayout()
{
    QGraphicsLayout *layout = MBasicListItem::createLayout();
    titleLabelWidget()->setStyleName("CommonSingleTitleInverted");
    return layout;
}

void DisplayLangItem::clearLayout()
{
    MBasicListItem::clearLayout();
}
