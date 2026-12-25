#ifndef DRILLDOWNITEM_H
#define DRILLDOWNITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class QGraphicsItem;
class QGraphicsLayout;

class DrillDownItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DrillDownItem(QGraphicsItem *);
    virtual ~DrillDownItem();
    virtual QGraphicsLayout *createLayout();

private:
    // members: see notes
};

#endif
