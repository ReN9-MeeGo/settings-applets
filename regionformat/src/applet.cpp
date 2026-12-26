#include "applet.h"
#include "brief.h"
#include "mainview.h"
#include "regionmodel.h"
#include "regionview.h"
#include "textid.h"
#include <MAction>
#include <MLibrary>
#include <QCoreApplication>
#include <QMap>
#include <QtPlugin>

M_LIBRARY
Q_EXPORT_PLUGIN2(regionformat, Applet)

int Applet::partID(const QString &partStr)
{
    static QMap<QString, int> ids;
    if (ids.isEmpty()) {
        ids.insert("Main", View::Main);
        ids.insert("Region", View::Region);
    }
    int id = ids[partStr];
    return id ? id : View::Main;
}

void Applet::init()
{
}

// The start-up wizard shows the list at once, so it is filled here
Applet::Applet() :
    currentView(View::None),
    referer(View::None)
{
    if (qApp) {
        if (qApp->applicationName() == "Meego Startup Wizard") {
            RegionModel::instance();
        }
    }
}

DcpStylableWidget *Applet::constructStylableWidget(int widgetId)
{
    DcpStylableWidget *view = 0;
    if (widgetId == View::Main) {
        view = new MainView;
        connect(view, SIGNAL(refererToChangeWidget(View::Id)), this, SLOT(refererToChangeWidgetSlot(View::Id)));
        currentView = View::Main;
    }
    return view;
}

MSheet *Applet::constructSheet(int widgetId)
{
    if (widgetId == View::Region) {
        RegionView *view = new RegionView;
        currentView = View::Region;
        return view;
    }
    return 0;
}

DcpBrief *Applet::constructBrief(int)
{
    return new Brief;
}

void Applet::refererToChangeWidgetSlot(View::Id id)
{
    referer = id;
}

QString Applet::title() const
{
    QString text;
    switch (currentView) {
    case View::Region:
        text = qtTrId(TextId::RegionViewTitle);
        break;
    default:
        text = qtTrId(TextId::AppletTitle);
        break;
    }
    return text;
}

QVector<MAction *> Applet::viewMenuItems()
{
    return QVector<MAction *>();
}
