#ifndef DISPLAYLANGITEM_H
#define DISPLAYLANGITEM_H

#include <MBasicListItem>

//! A language in the list.
class DisplayLangItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DisplayLangItem(QGraphicsItem *parent = 0);
    virtual ~DisplayLangItem();

protected:
    virtual QGraphicsLayout *createLayout();
    virtual void clearLayout();
};

#endif
