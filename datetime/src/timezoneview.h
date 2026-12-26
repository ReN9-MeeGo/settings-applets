#ifndef TIMEZONEVIEW_H
#define TIMEZONEVIEW_H

#include "timezonecell.h"
#include <MAbstractCellCreator>
#include <MSheet>
#include <QModelIndex>
#include <QString>

class MList;
class QGraphicsLinearLayout;

class TimezoneContentItemCreator : public MAbstractCellCreator<TimeZoneCell>    // sizeof 0x1c
{
public:
    TimezoneContentItemCreator();
    virtual ~TimezoneContentItemCreator();

    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;

    void setHighlightText(const QString &text)
    {
        highlightText = text;
        highlightText.replace(QString("\\+"), QString("+"));
    }

private:
    QString formatText(QString text) const;

    QString highlightStyle;     // 0x14
    QString highlightText;      // 0x18
};

//! The page that sets the time zone.
class TimeZoneView : public MSheet    // sizeof 0x30
{
    Q_OBJECT

public:
    TimeZoneView();
    virtual ~TimeZoneView();

    QString title() const;

protected:
    virtual void dismissEvent(MDismissEvent *event);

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

private:
    void initWidget();
    void addHeader();
    QModelIndex indexOfCurrentTimeZone() const;
    QModelIndex translateModelIndex(const QModelIndex &index) const;
    void showTextEdit(bool show);
    void selectItem(const QModelIndex &index);
    QGraphicsLinearLayout *getLayout();
    void setDoneButtonEnabled(bool enabled);

    int unused1;                                // 0x1c
    bool unused2;                               // 0x20
    bool listInitialized;                       // 0x21
    MList *list;                                // 0x24
    TimezoneContentItemCreator *itemCreator;    // 0x28
    QString selectedTimezone;                   // 0x2c
};

#endif
