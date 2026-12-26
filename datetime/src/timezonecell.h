#ifndef TIMEZONECELL_H
#define TIMEZONECELL_H

#include <MBasicListItem>
#include <MLabel>

//! A time zone in the list.
class TimeZoneCell : public MBasicListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    TimeZoneCell() :
        MBasicListItem(MBasicListItem::TitleWithSubtitle)
    {
        init();
    }
    virtual ~TimeZoneCell() {}

    void init()
    {
        titleLabelWidget()->setStyleName("CommonTitleInverted");
        subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
        setStyleName("CommonPanelInverted");
    }
};

#endif
