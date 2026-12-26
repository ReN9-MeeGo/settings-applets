#ifndef DRILLLISTITEM_H
#define DRILLLISTITEM_H

#include <MBasicListItem>

class MImageWidget;

//! An item with an arrow that opens another page.
class DrillListItem : public MBasicListItem    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit DrillListItem(QGraphicsWidget *parent = 0);
    virtual ~DrillListItem();

    void setDisabled(bool disabled);

protected:
    virtual QGraphicsLayout *createLayout();

private:
    MImageWidget *arrow;        // 0x20
};

#endif
