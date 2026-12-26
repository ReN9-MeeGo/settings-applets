#ifndef TIMEPICKERVIEW_P_H
#define TIMEPICKERVIEW_P_H

#include <MLocale>
#include <QObject>
#include <QSize>
#include <QString>

class QPixmap;
class TimePicker;

class TimePickerViewPrivate : public QObject    // sizeof 0x48
{
    Q_OBJECT

public:
    enum Hand { Hours, Minutes, None };

    TimePickerViewPrivate();
    virtual ~TimePickerViewPrivate();

    QString getFormatedNumberWithLeadingZero(int number) const;

    TimePicker *controller;               // 0x08
    const QPixmap *discMinutes;           // 0x0c
    const QPixmap *discHours;             // 0x10
    const QPixmap *light;                 // 0x14
    QSize dialSize;                       // 0x18
    QSize hourDialSize;                   // 0x20
    int activeHand;                       // 0x28
    qreal hourAngle;                      // 0x2c
    qreal minuteAngle;                    // 0x30
    qreal offset;                         // 0x34, always 0
    MLocale locale;                       // 0x38
    MLocale::TimeFormat24h timeFormat;    // 0x44
};

#endif
