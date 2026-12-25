#ifndef DRILLDOWNLISTITEM_H
#define DRILLDOWNLISTITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class MImageWidget;
class QGraphicsItem;
class QGraphicsLayout;

class DrillDownListItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    DrillDownListItem(MBasicListItem::ItemStyle, QGraphicsItem *);
    virtual ~DrillDownListItem();
    virtual QGraphicsLayout *createLayout();
    virtual void setImageWidget(MImageWidget *);
    virtual MImageWidget *imageWidget();
    virtual void createSpacer();    // ?

private:
    // members: see notes
};

#endif
