#ifndef SETTINGS_H
#define SETTINGS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <CellularQt/SIM>
#include <QDateTime>
#include <QObject>
#include <QString>
#include <qmdisplaystate.h>
#include <qmtime.h>

using namespace Cellular;
using namespace Cellular::SIM;

enum TimeFormatId { TimeFormatId_0 };    // values unknown
enum ClockTypeId { ClockTypeId_0 };

class Settings : public QObject
{
    Q_OBJECT

public:
    explicit Settings(QObject *);
    virtual ~Settings();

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

public:
    void setTime(int, int);
    void setDate(int, int, int);
    void setDateTime(const QDateTime &);
    void getAutoSync();    // ?
    void autoSystemTime();    // ?
    void autoTimeZone();    // ?
    void setAutoSync(bool);
    void setAutoTimeZone(bool);
    void setTimezone(QString);
    void getTimezone();    // ?
    void getEffectiveTimeFormat();    // ?
    void getTimeFormat();    // ?
    void getClockType();    // ?
    void instance();    // ?
    void updateListSeparator();    // ?
    void setAutoSystemTime(bool);
    void cellularNetworkIsAvailable();    // ?
    void getDate(int &, int &, int &) const;    // ?
    void getTime(int &, int &) const;    // ?
    void setTimeFormat(TimeFormatId);
    void setClockType(ClockTypeId);
    void listSeparator() const;    // ?
    void isSimInserted();    // ?

private:
    // members: see notes
};

#endif
