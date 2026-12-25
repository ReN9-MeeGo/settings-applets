#ifndef DATEPICKER_H
#define DATEPICKER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MSheet>
#include <MStylableWidget>
#include <QAbstractListModel>
#include <QDate>
#include <QGraphicsWidget>
#include <QModelIndex>
#include <QVariant>
#include "datepickerstyle.h"

class DatePickerHighlighter;
class MCalendar;
class MWidget;
class MWidgetStyleContainer;
class QGraphicsItem;
class QGraphicsSceneMouseEvent;
class QGraphicsSceneResizeEvent;
class QPainter;
class QStyleOptionGraphicsItem;
class QWidget;

class Q_DECL_EXPORT DatePicker : public MStylableWidget
{
    Q_OBJECT
    M_STYLABLE_WIDGET(DatePickerStyle)

public:
    DatePicker(const QDate &, const MCalendar &, QGraphicsItem *, bool);
    DatePicker(QGraphicsItem *, bool);
    virtual ~DatePicker();
    virtual void resizeEvent(QGraphicsSceneResizeEvent *);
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
    MSheet*monthDialog();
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

public:
    void setWorkingDays(int);
    void setWorkingDay(int, bool);
    void firstVisibleDate() const;    // ?
    void setSelectedDay(int, int, int);
    void setSelectedDay(const QDate &);
    void setEarliestAllowedDay(int, int, int);
    void setLatestAllowedDay(int, int, int);
    void setFirstDayOfWeek(int);
    void updateContent();    // ?
    void currentMonth() const;    // ?
    void setHighlighter(DatePickerHighlighter *);
    void hideMonthDialog();    // ?
    void setWeekNumbersVisible(bool);
    void weekNumbersVisible();    // ?
    void setWeekDayNamesVisible(bool);
    void weekDayNamesVisible();    // ?
    void selectedDay() const;    // ?
    void workingDay(int) const;    // ?
    void firstDayOfWeek() const;    // ?

private:
    // members: see notes
};

class DatePickerPrivate
{

public:
    virtual ~DatePickerPrivate();

private:
    // members: see notes
};

class MonthGridWidget : public MStylableWidget
{

public:
    virtual ~MonthGridWidget();
    virtual void applyStyle();

private:
    // members: see notes
};

class MonthListModel : public QAbstractListModel
{

public:
    virtual ~MonthListModel();
    virtual QModelIndex index(int, int, const QModelIndex &) const;
    virtual QModelIndex parent(const QModelIndex &) const;
    virtual int rowCount(const QModelIndex &) const;
    virtual int columnCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;

private:
    // members: see notes
};

class MonthGridDelegate : public QGraphicsWidget
{

public:
    virtual ~MonthGridDelegate();
    virtual void paint(QPainter *, const QStyleOptionGraphicsItem *, QWidget *);

private:
    // members: see notes
};

#endif
