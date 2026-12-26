#include "brief.h"
#include "settings.h"
#include "textid.h"
#include "viewid.h"
#include <DcpWidgetTypes>
#include <MLocale>
#include <QDateTime>

QString Brief::titleText() const
{
    QString text;
    QDateTime now = QDateTime::currentDateTime();
    switch (partId) {
    case View::TimeZone:
        text = qtTrId(QtnCommSettingsTimeZone);
        break;
    case View::Date:
        text = qtTrId(QtnCommSettingsDate);
        break;
    case View::Time:
        text = qtTrId(QtnCommSettingsTime);
        break;
    default:
        text = qtTrId(QtnDateTimeTitle);
        break;
    }
    return text;
}

QString Brief::valueText() const
{
    MLocale locale;
    QString text;
    QDateTime now = QDateTime::currentDateTime();
    switch (partId) {
    case View::TimeZone:
        text = Settings::instance()->getTimezone();
        break;
    case View::Date:
        text = locale.formatDateTime(now, MLocale::DateFull, MLocale::TimeNone);
        break;
    case View::Time:
        text = locale.formatDateTime(now, MLocale::DateNone, MLocale::TimeShort);
        break;
    default:
        text = locale.formatDateTime(now, MLocale::DateShort, MLocale::TimeShort);
        break;
    }
    return text;
}

Brief::Brief(int partId) :
    partId(partId)
{
    Settings *settings = Settings::instance();
    if (partId == View::Time || partId == View::Main) {
        connect(settings, SIGNAL(timeChanged()), this, SIGNAL(valuesChanged()));
    }
    if (partId == View::Date) {
        connect(settings, SIGNAL(dateChanged()), this, SIGNAL(valuesChanged()));
    } else if (partId == View::TimeZone) {
        connect(settings, SIGNAL(datetimeSettingsChanged()), this, SIGNAL(valuesChanged()));
    }
    connect(settings, SIGNAL(datetimeChanged()), this, SIGNAL(valuesChanged()));
    connect(settings, SIGNAL(localeChanged()), this, SIGNAL(valuesChanged()));
}

Brief::~Brief()
{
}

int Brief::widgetTypeID() const
{
    return DcpWidgetType::Label;
}
