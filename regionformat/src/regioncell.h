#ifndef REGIONCELL_H
#define REGIONCELL_H

#include <MBasicListItem>
#include <MLabel>

//! A region in the list.
class RegionCell : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    RegionCell() :
        MBasicListItem(MBasicListItem::SingleTitle)
    {
        init();
    }

    void init()
    {
        titleLabelWidget()->setStyleName("CommonSingleTitleInverted");
        setStyleName("CommonPanelInverted");
    }
};

#endif
