#ifndef TIMEPICKER_H
#define TIMEPICKER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include <QList>

class MWidget;

class TimePicker : public MWidgetController    // sizeof 0x1c
{
    Q_OBJECT
    Q_PROPERTY(int minutes READ minutes WRITE setMinutes NOTIFY timeChanged USER true)
    Q_PROPERTY(int hours READ hours WRITE setHours NOTIFY timeChanged USER true)

public:
    TimePicker(int, int, MWidget *);
    virtual ~TimePicker();

signals:
    void timeChanged(int hours, int minutes);
    void discReleased();
    void discPressed(const bool &, const bool &);

protected slots:
    virtual void updateData(const QList<const char*> &modifications);

public:
    void setMinutes(int);
    int minutes();
    void setHours(int);
    int hours();

private:
    // members: see notes
};

#endif
