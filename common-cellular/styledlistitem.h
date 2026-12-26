#ifndef STYLEDLISTITEM_H
#define STYLEDLISTITEM_H

#include <MBasicListItem>

class QGraphicsItem;
class QGraphicsLayout;

// MBasicListItem with the inverted common styles
class StyledListItem : public MBasicListItem
{
    Q_OBJECT

public:
    explicit StyledListItem(MBasicListItem::ItemStyle style = MBasicListItem::SingleTitle, QGraphicsItem *parent = 0);
    virtual ~StyledListItem();

    virtual QGraphicsLayout *createLayout();
};

#endif
