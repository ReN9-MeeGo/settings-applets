#ifndef STYLEDLISTITEM_H
#define STYLEDLISTITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class QGraphicsItem;
class QGraphicsLayout;

class StyledListItem : public MBasicListItem
{
    Q_OBJECT

public:
    StyledListItem(MBasicListItem::ItemStyle, QGraphicsItem *);
    virtual ~StyledListItem();
    virtual QGraphicsLayout *createLayout();

private:
    // members: see notes
};

#endif
