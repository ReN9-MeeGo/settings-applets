#ifndef TIMEPICKERVIEW_H
#define TIMEPICKERVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetView>
#include <QList>
#include "timepickermodel.h"
#include "timepickerstyle.h"

class QGraphicsSceneMouseEvent;
class QPainter;
class QStyleOptionGraphicsItem;
class TimePicker;

class TimePickerView : public MWidgetView    // sizeof 0x68
{
    Q_OBJECT
    M_VIEW(TimePickerModel, TimePickerStyle)

public:
    explicit TimePickerView(TimePicker *);
    virtual ~TimePickerView();
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *);
    virtual void drawContents(QPainter *, const QStyleOptionGraphicsItem *) const;
    virtual void setupModel();
    virtual void applyStyle();
    virtual void computeAngle(float, float);    // ?

signals:
    void discReleased();
    void discPressed(const bool &, const bool &);

protected slots:
    virtual void updateData(const QList<const char*> &modifications);
    virtual void timeFormatChanged();
    void animateHours();
    void animateMinutes();

private:
    // members: see notes
};

#endif
