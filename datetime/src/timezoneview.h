#ifndef TIMEZONEVIEW_H
#define TIMEZONEVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractCellCreator>
#include <MSheet>
#include <QModelIndex>
#include <QString>
#include "timezonecell.h"

class MDismissEvent;
class MWidget;
class MWidgetRecycler;

class TimeZoneView : public MSheet    // sizeof 0x30
{
    Q_OBJECT

public:
    TimeZoneView();
    virtual ~TimeZoneView();
    virtual void dismissEvent(MDismissEvent *);

private slots:
    void displayEnteredSlot();
    void scrollToSelected();
    void onItemClicked(const QModelIndex &);
    void itemAcceptedSlot();
    void liveFilteringTextChangedSlot();
    void filteringVKBSlot();
    void hideEmptyTextEdit();
    void acceptTimeZone();
    void hideVKB();
    virtual void retranslateUi();

public:
    void initWidget();    // ?
    void indexOfCurrentTimeZone() const;    // ?
    void translateModelIndex(const QModelIndex &) const;    // ?
    void showTextEdit(bool);    // ?
    void selectItem(const QModelIndex &);    // ?
    void addHeader();    // ?
    void getLayout();    // ?
    void setDoneButtonEnabled(bool);
    void title() const;    // ?

private:
    // members: see notes
};

class TimezoneContentItemCreator : public MAbstractCellCreator<TimeZoneCell>    // sizeof 0x1c
{

public:
    TimezoneContentItemCreator();
    virtual ~TimezoneContentItemCreator();
    virtual MWidget *createCell(const QModelIndex &, MWidgetRecycler &) const;
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

public:
    void formatText(QString) const;    // ?

private:
    // members: see notes
};

#endif
