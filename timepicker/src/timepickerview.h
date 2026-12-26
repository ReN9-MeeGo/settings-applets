#ifndef TIMEPICKERVIEW_H
#define TIMEPICKERVIEW_H

#include <MWidgetView>
#include <QList>
#include "timepickermodel.h"
#include "timepickerstyle.h"

class QGraphicsSceneMouseEvent;
class QPainter;
class QStyleOptionGraphicsItem;
class QTimer;
class TimePicker;
class TimePickerViewPrivate;

class TimePickerView : public MWidgetView    // sizeof 0x68
{
    Q_OBJECT
    M_VIEW(TimePickerModel, TimePickerStyle)

public:
    explicit TimePickerView(TimePicker *controller);
    virtual ~TimePickerView();
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *event);
    virtual void drawContents(QPainter *painter, const QStyleOptionGraphicsItem *option) const;
    virtual void setupModel();
    virtual void applyStyle();
    virtual qreal computeAngle(qreal x, qreal y);

signals:
    void discReleased();
    void discPressed(const bool &, const bool &);

protected slots:
    virtual void updateData(const QList<const char*> &modifications);
    virtual void timeFormatChanged();
    void animateHours();
    void animateMinutes();

protected:
    TimePickerViewPrivate *const d_ptr;    // 0x0c

private:
    Q_DECLARE_PRIVATE(TimePickerView)

    qreal m_angle;               // 0x10
    qreal m_unused;              // 0x14, never touched
    qreal m_difference;          // 0x18
    qreal m_radians;             // 0x1c
    qreal m_pressX;              // 0x20, all points are relative to the centre
    qreal m_pressY;
    qreal m_releaseX;            // 0x28
    qreal m_releaseY;
    qreal m_moveX;               // 0x30
    qreal m_moveY;
    qreal m_radius;              // 0x38
    signed char m_targetHour;    // 0x3c
    signed char m_targetMinutes; // 0x3d
    signed char m_hourSteps;     // 0x3e, animation steps that are left
    short m_minuteSteps;         // 0x40
    QTimer *m_hourTimer;         // 0x44
    QTimer *m_minuteTimer;       // 0x48
    bool m_hoursPressed;         // 0x4c
    bool m_minutesPressed;       // 0x4d
    bool m_hoursChanged;         // 0x4e
    bool m_minutesChanged;       // 0x4f
    int m_oldHour;               // 0x50
    int m_hour;                  // 0x54
    int m_minute;                // 0x58
    qint64 m_feedbackTime;       // 0x60
};

#endif
