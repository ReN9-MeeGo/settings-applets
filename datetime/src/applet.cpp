#include "applet.h"
#include "brief.h"
#include "dateview.h"
#include "mainview.h"
#include "textid.h"
#include "timeview.h"
#include "timezonemodel.h"
#include "timezoneview.h"
#include <MAction>
#include <MLibrary>
#include <QCoreApplication>
#include <QMap>
#include <QtPlugin>

M_LIBRARY
Q_EXPORT_PLUGIN2(datetimeapplet, Applet)

int Applet::partID(const QString &partStr)
{
    static QMap<QString, int> ids;
    if (ids.isEmpty()) {
        ids.insert("Main", View::Main);
        ids.insert("Date", View::Date);
        ids.insert("Time", View::Time);
        ids.insert("TimeZone", View::TimeZone);
    }
    int id = ids[partStr];
    if (id) {
        return id;
    }
    qCritical("Requested part name '%s' is unknown and no partId belongs to it. Defaulting to main view.",
              qPrintable(partStr));
    return View::Main;
}

// The start-up wizard shows the time zones at once, so the model is made here
void Applet::init()
{
    referer = View::None;
    currentView = View::None;
    if (qApp) {
        if (qApp->applicationName() == "Meego Startup Wizard") {
            TimeZoneModel::instance();
        }
    }
}

DcpStylableWidget *Applet::constructStylableWidget(int)
{
    DcpStylableWidget *view = new MainView;
    connect(view, SIGNAL(refererToChangeWidget(View::Id)), this, SLOT(refererToChangeWidgetSlot(View::Id)));
    currentView = View::Main;
    return view;
}

MSheet *Applet::constructSheet(int widgetId)
{
    MSheet *sheet = 0;
    switch (widgetId) {
    case View::Time:
        sheet = new TimeView;
        currentView = View::Time;
        break;
    case View::Date:
        sheet = new DateView;
        currentView = View::Date;
        break;
    case View::TimeZone:
        sheet = new TimeZoneView;
        currentView = View::TimeZone;
        break;
    default:
        break;
    }
    return sheet;
}

QString Applet::title() const
{
    const char *id;
    switch (currentView) {
    case View::TimeZone:
        id = QtnCommSettingsTimeZone;
        break;
    case View::Date:
        id = QtnCommTimeDatepickerTitle;
        break;
    case View::Time:
        id = QtnCommTimeTimepickerTitle;
        break;
    default:
        id = QtnCommSettingsDate;
        break;
    }
    return qtTrId(id);
}

DcpBrief *Applet::constructBrief(int partId)
{
    return new Brief(partId);
}

void Applet::refererToChangeWidgetSlot(View::Id id)
{
    referer = id;
}

QVector<MAction *> Applet::viewMenuItems()
{
    return QVector<MAction *>();
}
