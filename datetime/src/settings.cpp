#include "settings.h"
#include <MGConfItem>
#include <MLocale>
#include <QStringBuilder>
#include <QDebug>

static const struct {
    const char *timeFormat;
    const char *clockType;
} keys = {
    "/meegotouch/i18n/time_format_24h",
    "/meegotouch/i18n/clock_type"
};

bool Settings::setTime(int hour, int minute)
{
    QDateTime dateTime;
    dateTime.setTime(QTime(hour, minute));
    dateTime.setDate(QDate::currentDate());
    if (!setDateTime(dateTime)) {
        qCritical("Could not set time to %s", qPrintable(dateTime.toString("yyyy/MM/dd - hh:mm")));
        return false;
    }
    emit timeChanged();
    return true;
}

bool Settings::setDate(int year, int month, int day)
{
    QDateTime dateTime;
    dateTime.setDate(QDate(year, month, day));
    dateTime.setTime(QTime::currentTime());
    if (!setDateTime(dateTime)) {
        qCritical("Could not set date to %s", qPrintable(dateTime.toString("yyyy/MM/dd - hh:mm")));
        return false;
    }
    emit dateChanged();
    return true;
}

bool Settings::setDateTime(const QDateTime &dateTime)
{
    if (getAutoSync()) {
        setAutoSync(false);
    }
    qDebug("Settings datetime in %s to %s", Q_FUNC_INFO, qPrintable(dateTime.toString("yyyy/MM/dd - hh:mm")));
    return qmTime.setTime(dateTime.toTime_t());
}

bool Settings::getAutoSync()
{
    return cellularNetworkIsAvailable() && autoSystemTime();
}

bool Settings::autoSystemTime()
{
    MeeGo::QmTime::AutoSystemTimeStatus status = qmTime.autoSystemTime();
    if (status == MeeGo::QmTime::AutoSystemTimeUnknown) {
        qWarning() << "There is an error getting auto system time";
    }
    return status == MeeGo::QmTime::AutoSystemTimeOn;
}

bool Settings::autoTimeZone()
{
    MeeGo::QmTime::AutoTimeZoneStatus status = qmTime.autoTimeZone();
    if (status == MeeGo::QmTime::AutoTimeZoneUnknown) {
        qWarning() << "There is an error getting auto timezone";
    }
    return status == MeeGo::QmTime::AutoTimeZoneOn;
}

bool Settings::setAutoSync(bool enable)
{
    if (setAutoSystemTime(enable) && setAutoTimeZone(enable)) {
        emit datetimeSettingsChanged();
        return true;
    }
    return false;
}

bool Settings::setAutoTimeZone(bool enable)
{
    if (enable && !cellularNetworkIsAvailable()) {
        qCritical("Cellular network is not available: could not turn on auto timezone");
        return false;
    }
    if (!enable) {
        return setTimezone(getTimezone());
    }
    if (qmTime.setAutoTimeZone(MeeGo::QmTime::AutoTimeZoneOn)) {
        bool result = qmTime.autoTimeZone();
        if (result != enable) {
            qCritical("QmTime::setAutoTimeZone(%s) returned true but autoTimeZone() returned %s",
                      enable ? "true" : "false", result ? "true" : "false");
        }
        return true;
    }
    qCritical("Could not turn %s auto system time", enable ? "on" : "off");
    return false;
}

bool Settings::setTimezone(QString timezone)
{
    if (!qmTime.setTimezone(timezone)) {
        qCritical() << "Could not set timezone " << timezone;
        return false;
    }
    return true;
}

QString Settings::getTimezone()
{
    QString timezone;
    if (!qmTime.getTimezone(timezone)) {
        qCritical("Error during asking QmTime for timezone");
    }
    qDebug("Reported timezone in use: %s", qPrintable(timezone));
    return timezone;
}

TimeFormatId Settings::getEffectiveTimeFormat()
{
    TimeFormatId format = getTimeFormat();
    if (format != TimeFormatDefault) {
        return format;
    }
    MLocale::TimeFormat24h localeFormat = locale->defaultTimeFormat24h();
    switch (localeFormat) {
    case MLocale::TwelveHourTimeFormat24h:
        return TimeFormat12;
    case MLocale::TwentyFourHourTimeFormat24h:
        return TimeFormat24;
    default:
        qWarning("MLocale::defaultTimeFormat24h() returned %d", localeFormat);
        return TimeFormat24;
    }
}

TimeFormatId Settings::getTimeFormat()
{
    QString value = timeFormatItem->value().toString();
    if (value == "12") {
        return TimeFormat12;
    } else if (value == "24") {
        return TimeFormat24;
    }
    return TimeFormatDefault;
}

ClockTypeId Settings::getClockType()
{
    QString value = clockTypeItem->value().toString();
    if (value == "analog") {
        return ClockTypeAnalog;
    } else if (value == "digital") {
        return ClockTypeDigital;
    }
    return ClockTypeAnalog;
}

Settings::Settings(QObject *parent) :
    QObject(parent),
    simStatus(SIMStatus::NoSIM),
    timeFormatItem(0)
{
    timeFormatItem = new MGConfItem(keys.timeFormat);
    clockTypeItem = new MGConfItem(keys.clockType);
    connect(timeFormatItem, SIGNAL(valueChanged()), this, SIGNAL(datetimeSettingsChanged()));
    connect(clockTypeItem, SIGNAL(valueChanged()), this, SIGNAL(datetimeSettingsChanged()));
    connect(&qmTime, SIGNAL(timeOrSettingsChanged(MeeGo::QmTime::WhatChanged)),
            this, SLOT(timeOrSettingsChangedSlot(MeeGo::QmTime::WhatChanged)));
    connect(&sim, SIGNAL(statusChanged (SIMStatus::Status)), this, SLOT(onSimStatusChanged (SIMStatus::Status)));
    connect(&sim, SIGNAL(statusComplete (SIMStatus::Status, SIMError)),
            this, SLOT(onSimStatusChanged (SIMStatus::Status)));
    sim.status();
    lastTime = QTime::currentTime();
    lastDate = QDate::currentDate();
    connect(&timer, SIGNAL(timeout()), this, SLOT(timerTimeoutSlot()));

    localeTimer.setSingleShot(true);
    localeTimer.setInterval(100);
    connect(&localeTimer, SIGNAL(timeout()), this, SIGNAL(localeChanged()));

    displayStateChangedSlot(MeeGo::QmDisplayState::On);
    connect(&displayState, SIGNAL(displayStateChanged(MeeGo::QmDisplayState::DisplayState)),
            this, SLOT(displayStateChangedSlot(MeeGo::QmDisplayState::DisplayState)));

    locale = new MLocale;
    locale->connectSettings();
    connect(locale, SIGNAL(settingsChanged()), this, SLOT(localeChangedSlot()));
    updateListSeparator();
}

Settings::~Settings()
{
    delete timeFormatItem;
    delete clockTypeItem;
    locale->disconnectSettings();
    delete locale;
}

Settings *Settings::instance()
{
    static Settings settings;
    return &settings;
}

void Settings::localeChangedSlot()
{
    localeTimer.start();
    updateListSeparator();
}

void Settings::updateListSeparator()
{
    // U+060C, the comma of the Arabic script
    QString arabicSeparator = QString(QChar(0x60c)) % " ";
    separator = (locale->language() == "ar" || locale->language() == "fa") ? arabicSeparator : QString(", ");
}

void Settings::timeOrSettingsChangedSlot(MeeGo::QmTime::WhatChanged what)
{
    switch (what) {
    case MeeGo::QmTime::TimeChanged:
        emit datetimeSettingsChanged();
        emit datetimeChanged();
        break;
    case MeeGo::QmTime::OnlySettingsChanged:
        emit datetimeSettingsChanged();
        break;
    default:
        qCritical("Qmtime returned unknown changed status : %d", what);
        break;
    }
}

bool Settings::setAutoSystemTime(bool enable)
{
    if (enable && !cellularNetworkIsAvailable()) {
        qCritical("Cellular network is not available: could not turn on network time autosync");
        return false;
    }
    if (qmTime.setAutoSystemTime(enable ? MeeGo::QmTime::AutoSystemTimeOn : MeeGo::QmTime::AutoSystemTimeOff)) {
        bool result = qmTime.autoSystemTime();
        if (result != enable) {
            qCritical("QmTime::setAutoSystemTime(%s) returned true but autoSystemTime() returned %s",
                      enable ? "true" : "false", result ? "true" : "false");
        }
        return true;
    }
    qCritical("Could not turn %s auto system time", enable ? "on" : "off");
    return false;
}

bool Settings::cellularNetworkIsAvailable()
{
    SystemControl::Status status = systemControl.status();
    sim.status();
    return systemControl.isValid() && (status == SystemControl::FullService || status == SystemControl::LimitedService);
}

void Settings::getDate(int &year, int &month, int &day) const
{
    QDate date;
    date = QDate::currentDate();
    year = date.year();
    month = date.month();
    day = date.day();
}

void Settings::timerTimeoutSlot()
{
    int hour, minute;
    getTime(hour, minute);
    if (lastTime.hour() != hour || lastTime.minute() != minute) {
        lastTime.setHMS(hour, minute, 0);
        emit timeChanged();
        if (lastDate != QDate::currentDate()) {
            emit dateChanged();
            lastDate = QDate::currentDate();
        }
    }
}

void Settings::getTime(int &hour, int &minute) const
{
    QTime time;
    time = QTime::currentTime();
    hour = time.hour();
    minute = time.minute();
}

void Settings::setTimeFormat(TimeFormatId format)
{
    switch (format) {
    case TimeFormatDefault:
        timeFormatItem->set("");
        break;
    case TimeFormat12:
        timeFormatItem->set("12");
        break;
    case TimeFormat24:
        timeFormatItem->set("24");
        break;
    default:
        qWarning("invalid timeformat id: %d", format);
        break;
    }
}

void Settings::setClockType(ClockTypeId type)
{
    switch (type) {
    case ClockTypeAnalog:
        clockTypeItem->set("analog");
        break;
    case ClockTypeDigital:
        clockTypeItem->set("digital");
        break;
    default:
        qWarning("invalid clock type: %d", type);
        break;
    }
}

void Settings::displayStateChangedSlot(MeeGo::QmDisplayState::DisplayState state)
{
    if (state == MeeGo::QmDisplayState::On || state == MeeGo::QmDisplayState::Dimmed) {
        if (!timer.isActive()) {
            timer.start(1000);
        }
    } else {
        if (timer.isActive()) {
            timer.stop();
        }
    }
}

QString Settings::listSeparator() const
{
    return separator;
}

bool Settings::isSimInserted()
{
    return simStatus == SIMStatus::Ok;
}

void Settings::onSimStatusChanged(SIMStatus::Status status)
{
    simStatus = status;
}
