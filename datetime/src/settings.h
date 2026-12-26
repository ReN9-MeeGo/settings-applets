#ifndef SETTINGS_H
#define SETTINGS_H

#include <CellularQt/SIM>
#include <CellularQt/SystemControl>
#include <QDateTime>
#include <QObject>
#include <QString>
#include <QTimer>
#include <qmdisplaystate.h>
#include <qmtime.h>

class MGConfItem;
class MLocale;

using namespace Cellular;
using namespace Cellular::SIM;

enum TimeFormatId { TimeFormatDefault, TimeFormat12, TimeFormat24 };
enum ClockTypeId { ClockTypeAnalog, ClockTypeDigital };

//! Date, time and time zone of the phone and the settings about them.
class Settings : public QObject    // sizeof 0x88
{
    Q_OBJECT

public:
    explicit Settings(QObject *parent = 0);
    virtual ~Settings();

    static Settings *instance();

    bool setTime(int hour, int minute);
    bool setDate(int year, int month, int day);
    bool setDateTime(const QDateTime &dateTime);
    void getTime(int &hour, int &minute) const;
    void getDate(int &year, int &month, int &day) const;

    bool getAutoSync();
    bool setAutoSync(bool enable);
    bool autoSystemTime();
    bool setAutoSystemTime(bool enable);
    bool autoTimeZone();
    bool setAutoTimeZone(bool enable);

    bool setTimezone(QString timezone);
    QString getTimezone();

    TimeFormatId getTimeFormat();
    TimeFormatId getEffectiveTimeFormat();
    void setTimeFormat(TimeFormatId format);
    ClockTypeId getClockType();
    void setClockType(ClockTypeId type);

    bool cellularNetworkIsAvailable();
    bool isSimInserted();
    QString listSeparator() const;

signals:
    void datetimeSettingsChanged();
    void datetimeChanged();
    void timeChanged();
    void dateChanged();
    void networkAvailabilityChanged(bool available);
    void localeChanged();

private slots:
    void timeOrSettingsChangedSlot(MeeGo::QmTime::WhatChanged);
    void timerTimeoutSlot();
    void displayStateChangedSlot(MeeGo::QmDisplayState::DisplayState);
    void onSimStatusChanged(SIMStatus::Status status);
    void localeChangedSlot();

private:
    void updateListSeparator();

    SIMStatus sim;                          // 0x8
    SIMStatus::Status simStatus;            // 0x14
    SystemControl systemControl;            // 0x18
    MeeGo::QmTime qmTime;                   // 0x24
    QTimer timer;                           // 0x30
    QTimer localeTimer;                     // 0x48
    QTime lastTime;                         // 0x60
    QDate lastDate;                         // 0x64
    MeeGo::QmDisplayState displayState;     // 0x68
    QString unused;                         // 0x74
    MGConfItem *timeFormatItem;             // 0x78
    MGConfItem *clockTypeItem;              // 0x7c
    MLocale *locale;                        // 0x80
    QString separator;                      // 0x84
};

#endif
