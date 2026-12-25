#ifndef DISPLAYLANGITEM_H
#define DISPLAYLANGITEM_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class QGraphicsItem;
class QGraphicsLayout;

class DisplayLangItem : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit DisplayLangItem(QGraphicsItem *);
    virtual ~DisplayLangItem();
    virtual QGraphicsLayout *createLayout();
    virtual void clearLayout();

private:
    // members: see notes
};

#endif
