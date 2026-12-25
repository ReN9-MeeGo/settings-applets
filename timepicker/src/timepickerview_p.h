#ifndef TIMEPICKERVIEW_P_H
#define TIMEPICKERVIEW_P_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>

class TimePickerViewPrivate : public QObject    // sizeof 0x48
{
    Q_OBJECT

public:
    TimePickerViewPrivate();
    virtual ~TimePickerViewPrivate();

public:
    void getFormatedNumberWithLeadingZero(int) const;    // ?

private:
    // members: see notes
};

#endif
