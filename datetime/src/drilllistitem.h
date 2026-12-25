#ifndef DRILLLISTITEM_H
#define DRILLLISTITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class QGraphicsLayout;
class QGraphicsWidget;

class DrillListItem : public MBasicListItem    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit DrillListItem(QGraphicsWidget *);
    virtual ~DrillListItem();
    virtual QGraphicsLayout *createLayout();

public:
    void setDisabled(bool);

private:
    // members: see notes
};

#endif
