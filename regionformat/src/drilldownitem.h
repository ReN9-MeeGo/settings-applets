#ifndef DRILLDOWNITEM_H
#define DRILLDOWNITEM_H

#include <MBasicListItem>

//! List item with title, subtitle and a drill down arrow.
class DrillDownItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DrillDownItem(QGraphicsItem *parent = 0);
    virtual ~DrillDownItem();

protected:
    virtual QGraphicsLayout *createLayout();
};

#endif
