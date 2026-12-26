#ifndef TIMEPICKER_H
#define TIMEPICKER_H

#include <MWidgetController>
#include <QList>
#include "timepickermodel.h"

class MWidget;

// a clock face with two hands
class TimePicker : public MWidgetController    // sizeof 0x1c
{
    Q_OBJECT
    M_CONTROLLER(TimePicker)
    Q_PROPERTY(int minutes READ minutes WRITE setMinutes NOTIFY timeChanged USER true)
    Q_PROPERTY(int hours READ hours WRITE setHours NOTIFY timeChanged USER true)

public:
    explicit TimePicker(int hours = 7, int minutes = 0, MWidget *parent = 0);
    virtual ~TimePicker();

    void setMinutes(int minutes);
    int minutes();
    void setHours(int hours);
    int hours();

signals:
    void timeChanged(int hours, int minutes);
    void discReleased();
    void discPressed(const bool &, const bool &);

protected slots:
    virtual void updateData(const QList<const char*> &modifications);
};

#endif
