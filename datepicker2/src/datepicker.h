#ifndef DATEPICKER_H
#define DATEPICKER_H

#include <MCalendar>
#include <MNamespace>
#include <MStylableWidget>
#include <QDate>
#include "datepickerstyle.h"

class DatePickerPrivate;
class MSheet;
class QGraphicsSceneMouseEvent;
class QGraphicsSceneResizeEvent;
class QModelIndex;

// Marks days with an event. The names are guesses, the class is only known from its two virtual calls.
class DatePickerHighlighter
{
public:
#ifdef NON_MATCHING
    virtual ~DatePickerHighlighter() {}
#endif
    virtual bool isHighlighted(const QDate &date) = 0;
    virtual void visibleDatesChanged(const QDate &first, const QDate &last) = 0;
};

class Q_DECL_EXPORT DatePicker : public MStylableWidget    // sizeof 0x24
{
    Q_OBJECT
    M_STYLABLE_WIDGET(DatePickerStyle)

public:
    DatePicker(const QDate &date, const MCalendar &calendar, QGraphicsItem *parent = NULL, bool markToday = true);
    DatePicker(QGraphicsItem *parent = NULL, bool markToday = true);
    virtual ~DatePicker();

    QDate currentMonth() const;
    QDate selectedDay() const;
    QDate firstVisibleDate() const;
    int firstDayOfWeek() const;
    bool workingDay(int day) const;
    bool weekDayNamesVisible();
    bool weekNumbersVisible();

    void setSelectedDay(const QDate &date);
    void setSelectedDay(int year, int month, int day);
    void setEarliestAllowedDay(int year, int month, int day);
    void setLatestAllowedDay(int year, int month, int day);
    void setFirstDayOfWeek(int day);
    void setWorkingDays(int days);
    void setWorkingDay(int day, bool working);
    void setWeekDayNamesVisible(bool visible);
    void setWeekNumbersVisible(bool visible);
    void setHighlighter(DatePickerHighlighter *highlighter);
    void updateContent();
    void hideMonthDialog();

    virtual void resizeEvent(QGraphicsSceneResizeEvent *event);
    virtual void retranslateUi();
    virtual void applyStyle();

signals:
    void repaint() const;
    void daySelected(int year, int month, int day);
    void monthChanged(int year, int month);

public slots:
    void prevMonth();
    void nextMonth();
    void scrollToDate(int year, int month, int day);

private slots:
    MSheet *monthDialog();
    void panGestureRecognized();
    void scrollingStarted();
    void scrollingStopped();
    void itemAboutToReappear(QGraphicsWidget *widget, bool fromLeft);
    void mousePressed(QGraphicsSceneMouseEvent *event);
    void mouseMoved(QGraphicsSceneMouseEvent *event);
    void mouseReleased(QGraphicsSceneMouseEvent *event);
    void monthButtonClicked();
    void monthSheetCanceled();
    void monthSheetDone();
    void monthSelected(const QModelIndex &index);
    void orientationChanged(const M::Orientation &orientation);
    void delayedUpdate();
    void flushCache();
    void magnifierTimerExpired();
    void delayedNotifyHighlighter();

private:
    Q_DECLARE_PRIVATE(DatePicker)
    friend class MonthGridWidget;
    friend class MonthGridDelegate;

    DatePickerPrivate *d_ptr;    // 0x20
};

#endif
