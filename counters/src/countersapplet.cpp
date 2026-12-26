#include "countersapplet.h"

#include <MLibrary>
#include <QtPlugin>
#include "countersbrief.h"
#include "datacounterwidget.h"
#include "debug.h"

Q_EXPORT_PLUGIN2(countersapplet, CountersApplet)

M_LIBRARY

void CountersApplet::init()
{
    TRACE;
    m_brief = 0;
}

QString CountersApplet::title() const
{
    TRACE;
    return qtTrId("qtn_comm_cellular_counters");
}

DcpWidget *CountersApplet::constructWidget(int widgetId)
{
    TRACE << widgetId;
    if (!m_widget)
        m_widget = new DataCounterWidget(true);
    return m_widget;
}

DcpBrief *CountersApplet::constructBrief(int partId)
{
    Q_UNUSED(partId);
    TRACE;
    if (!m_brief)
        m_brief = new CountersBrief();
    return m_brief;
}
