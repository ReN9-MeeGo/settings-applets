#ifndef REGIONHEADERCELL_H
#define REGIONHEADERCELL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MBasicListItem>

class QGraphicsLayout;

class RegionHeaderCell : public MBasicListItem
{
    Q_OBJECT

public:
    virtual ~RegionHeaderCell() {}
    virtual QGraphicsLayout *createLayout() { return 0; }    // body is a guess

private:
    // members: see notes
};

#endif
