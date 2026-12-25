#ifndef DRILLDOWNLISTITEM_H
#define DRILLDOWNLISTITEM_H

#include <MBasicListItem>

class MImageWidget;
class QGraphicsItem;
class QGraphicsLayout;
class QGraphicsWidget;

// list item with an arrow on the right
class DrillDownListItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DrillDownListItem(MBasicListItem::ItemStyle style = MBasicListItem::SingleTitle, QGraphicsItem *parent = 0);
    virtual ~DrillDownListItem();

    virtual QGraphicsLayout *createLayout();
    virtual void setImageWidget(MImageWidget *imageWidget);
    virtual MImageWidget *imageWidget();

protected:
    virtual QGraphicsWidget *createSpacer();
};

#endif
