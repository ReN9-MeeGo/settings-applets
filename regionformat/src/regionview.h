#ifndef REGIONVIEW_H
#define REGIONVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractCellCreator>
#include <MSheet>
#include <MStylableWidget>
#include <QModelIndex>
#include "regioncell.h"
#include "regionheadercell.h"

class MDismissEvent;
class MWidget;
class MWidgetRecycler;

class RegionView : public MSheet    // sizeof 0x28
{
    Q_OBJECT

public:
    RegionView();
    virtual ~RegionView();
    virtual void retranslateUi();
    virtual void dismissEvent(MDismissEvent *);

public slots:
    void liveFilteringTextChanged();
    void filteringVKB();
    void hideEmptyTextEdit();

private slots:
    void displayEnteredSlot();
    void initListView();
    void onItemClicked(const QModelIndex &index);
    void itemAcceptedSlot(const QModelIndex &index);
    void selectCurrentRegion();
    void acceptRegion();
    void hideVKB();

public:
    void initWidget();    // ?
    void showTextEdit(bool);    // ?
    void addHeader();    // ?
    void scrollToSelected();    // ?
    void getCurrentRegionIdx();    // ?
    void translateModelIndex(const QModelIndex &);    // ?
    void setDoneButtonEnabled(bool);
    void callSelectCurrentRegion();    // ?
    void getLayout();    // ?

private:
    // members: see notes
};

class RegionContentHeaderCreator : public MAbstractCellCreator<RegionHeaderCell>
{

public:
    virtual ~RegionContentHeaderCreator();
    virtual MWidget *createCell(const QModelIndex &, MWidgetRecycler &) const;
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

private:
    // members: see notes
};

class RegionContentItemCreator : public MAbstractCellCreator<RegionCell>    // sizeof 0x1c
{

public:
    RegionContentItemCreator();
    virtual ~RegionContentItemCreator();
    virtual MWidget *createCell(const QModelIndex &, MWidgetRecycler &) const;
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

private:
    // members: see notes
};

class TitleWidget : public MStylableWidget
{

public:
    virtual ~TitleWidget();

private:
    // members: see notes
};

#endif
