#include "simapplet.h"

#include <MLibrary>
#include <QtPlugin>
#include "dcpsim.h"
#include "debug.h"
#include "simbrief.h"
#include "simwidget.h"

M_LIBRARY

Q_EXPORT_PLUGIN2(simapplet, SimApplet)

SimWidget *SimApplet::pageMain()
{
    TRACE;
    if (m_widget.isNull())
        m_widget = new SimWidget();
    return m_widget;
}

QString SimApplet::title() const
{
    TRACE;
    return qtTrId(DcpSim::SimCardText);
}

void SimApplet::init()
{
    TRACE;
    m_brief = 0;
}

DcpWidget *SimApplet::constructWidget(int widgetId)
{
    Q_UNUSED(widgetId);
    TRACE;
    return pageMain();
}

DcpBrief *SimApplet::constructBrief(int partId)
{
    Q_UNUSED(partId);
    TRACE;
    if (m_brief)
        return m_brief;
    m_brief = new SimBrief();
    return m_brief;
}
