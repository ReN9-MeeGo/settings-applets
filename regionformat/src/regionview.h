#ifndef REGIONVIEW_H
#define REGIONVIEW_H

#include "regioncell.h"
#include "regionheadercell.h"
#include <MAbstractCellCreator>
#include <MSheet>
#include <QModelIndex>

class MDismissEvent;
class MList;
class QGraphicsLinearLayout;

//! Creates the headers of the groups.
class RegionContentHeaderCreator : public MAbstractCellCreator<RegionHeaderCell>    // sizeof 0x14
{
public:
    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;
};

//! Creates the regions, with the text of the live filter highlighted.
class RegionContentItemCreator : public MAbstractCellCreator<RegionCell>    // sizeof 0x1c
{
public:
    RegionContentItemCreator();

    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;

    void setHighlightText(const QString &text) { highlightText = text; }

private:
    QString highlightText;      // 0x14
    QString highlightStyle;     // 0x18
};

//! Sheet to select a region.
class RegionView : public MSheet    // sizeof 0x28
{
    Q_OBJECT

public:
    RegionView();
    virtual ~RegionView();

    virtual void retranslateUi();

protected:
    virtual void dismissEvent(MDismissEvent *event);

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

private:
    void initWidget();
    void addHeader();
    void showTextEdit(bool show);
    void scrollToSelected();
    void setDoneButtonEnabled(bool enabled);
    void callSelectCurrentRegion();
    QModelIndex getCurrentRegionIdx();
    //! Maps an index of the region model through the proxy models of the list
    QModelIndex translateModelIndex(const QModelIndex &index);
    QGraphicsLinearLayout *getLayout();

    MList *list;                // 0x1c
    int unused;                 // 0x20
    bool selectionPending;      // 0x24
    bool listInitialized;       // 0x25
    bool regionAccepted;        // 0x26
};

#endif
