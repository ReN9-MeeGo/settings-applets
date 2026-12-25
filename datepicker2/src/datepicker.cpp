#include "datepicker.h"
#include <MAbstractCellCreator>
#include <MBasicListItem>

// Skeleton. The original has the moc code of MonthListItem in this unit, so the class is private to it.

class MonthListItem : public MBasicListItem
{
    Q_OBJECT

public:
    virtual ~MonthListItem();

private:
    // members: see notes
};

class ItemCreator : public MAbstractCellCreator<MonthListItem>
{

public:
    virtual ~ItemCreator();
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

private:
    // members: see notes
};

#include "datepicker.moc"
