#include "displaylangapplet.h"
#include "displaylangbrief.h"
#include "displaywidget.h"
#include "languagemodel.h"
#include "message.h"
#include <MAction>
#include <MLibrary>
#include <QCoreApplication>
#include <QtPlugin>

M_LIBRARY
Q_EXPORT_PLUGIN2(displaylanguage, DisplayLangApplet)

// The start-up wizard shows the list at once, so it is filled here
void DisplayLangApplet::init()
{
    if (qApp) {
        if (qApp->applicationName() == "Meego Startup Wizard") {
            LanguageModel::instance();
        }
    }
}

MSheet *DisplayLangApplet::constructSheet(int)
{
    DCP_FUNC_START
    DisplayWidget *widget = new DisplayWidget;
    DCP_FUNC_END
    return widget;
}

QString DisplayLangApplet::title() const
{
    DCP_FUNC_START
    QString text = qtTrId("qtn_comm_settings_language");
    DCP_FUNC_END
    return text;
}

QVector<MAction *> DisplayLangApplet::viewMenuItems()
{
    DCP_FUNC_START
    QVector<MAction *> items;
    DCP_FUNC_END
    return items;
}

DcpBrief *DisplayLangApplet::constructBrief(int)
{
    DCP_FUNC_START
    DisplayLangBrief *brief = new DisplayLangBrief;
    DCP_FUNC_END
    return brief;
}
