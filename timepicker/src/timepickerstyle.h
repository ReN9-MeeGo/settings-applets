#ifndef TIMEPICKERSTYLE_H
#define TIMEPICKERSTYLE_H


#include <MWidgetStyle>
#include <MFeedback>
#include <QColor>
#include <QFont>
#include <QPixmap>
#include <QSize>

class TimePickerStyle : public MWidgetStyle
{
    Q_OBJECT
    M_STYLE(TimePickerStyle)

    M_STYLE_PTR_ATTRIBUTE(QPixmap*, timepickerDiscMinutes, TimepickerDiscMinutes)
    M_STYLE_PTR_ATTRIBUTE(QPixmap*, timepickerDiscHours, TimepickerDiscHours)
    M_STYLE_PTR_ATTRIBUTE(QPixmap*, timepickerLightOne, TimepickerLightOne)
    M_STYLE_ATTRIBUTE(QSize, dialSize, DialSize)
    M_STYLE_ATTRIBUTE(QSize, normalHourDialSize, NormalHourDialSize)
    M_STYLE_ATTRIBUTE(QFont, font, Font)
    M_STYLE_ATTRIBUTE(QColor, minutesColor, MinutesColor)
    M_STYLE_ATTRIBUTE(QColor, hoursColor, HoursColor)
    M_STYLE_ATTRIBUTE(MFeedback, handsFeedback, HandsFeedback)
    M_STYLE_ATTRIBUTE(int, minFeedbackInterval, MinFeedbackInterval)
};

class TimePickerStyleContainer : public MWidgetStyleContainer
{
    M_STYLE_CONTAINER(TimePickerStyle)
};

#endif
