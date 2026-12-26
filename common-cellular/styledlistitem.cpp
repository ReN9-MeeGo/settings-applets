#include "styledlistitem.h"

#include <MLabel>

QGraphicsLayout *StyledListItem::createLayout()
{
    if (itemStyle() == SingleTitle || itemStyle() == IconWithTitle) {
        titleLabelWidget()->setStyleName("CommonSingleTitleInverted");
    } else if (itemStyle() == TitleWithSubtitle || itemStyle() == IconWithTitleAndSubtitle) {
        titleLabelWidget()->setStyleName("CommonTitleInverted");
        subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
    }
    return MBasicListItem::createLayout();
}

StyledListItem::StyledListItem(MBasicListItem::ItemStyle style, QGraphicsItem *parent) :
    MBasicListItem(style, parent)
{
    setStyleName("CommonPanelInverted");
}

StyledListItem::~StyledListItem()
{
}
