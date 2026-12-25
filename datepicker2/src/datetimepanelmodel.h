#ifndef DATETIMEPANELMODEL_H
#define DATETIMEPANELMODEL_H


#include <MWidgetModel>
#include <MLocale>
#include <QDateTime>
#include <QString>

class DateTimePanelModel : public MWidgetModel
{
    Q_OBJECT
    M_MODEL(DateTimePanelModel)

    M_MODEL_PROPERTY(QDateTime, dateTime, DateTime, true, QDateTime())
    M_MODEL_PROPERTY(MLocale::DateType, dateFormat, DateFormat, true, MLocale::DateFull)
    M_MODEL_PROPERTY(QString, customDateFormat, CustomDateFormat, true, QString())
    M_MODEL_PROPERTY(bool, icuCustomDateFormat, IcuCustomDateFormat, true, false)
    M_MODEL_PROPERTY(MLocale::TimeType, timeFormat, TimeFormat, true, MLocale::TimeFull)
    M_MODEL_PROPERTY(bool, am, Am, true, false)
    M_MODEL_PROPERTY(bool, clock12h, Clock12h, true, false)
    M_MODEL_PROPERTY(QString, amStyle, AmStyle, true, QString())
    M_MODEL_PROPERTY(QString, pmStyle, PmStyle, true, QString())
    M_MODEL_PROPERTY(QString, timeStyle, TimeStyle, true, QString())
    M_MODEL_PROPERTY(Qt::Alignment, amAlignment, AmAlignment, true, Qt::AlignCenter)
    M_MODEL_PTR_PROPERTY(MLocale*, locale, Locale, true, 0)
};

#endif
