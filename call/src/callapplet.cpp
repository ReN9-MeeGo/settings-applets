#include "callapplet.h"

#include <MLibrary>
#include <QtPlugin>
#include "callbrief.h"
#include "callwidget.h"
#include "dcpcall.h"
#include "debug.h"
#include "forwardingwidget.h"

M_LIBRARY

void CallApplet::init()
{
    TRACE;
    m_brief = 0;
}

DcpWidget *CallApplet::constructWidget(int widgetId)
{
    TRACE << widgetId;
    DcpWidget *widget;
    if (widgetId == 1) {
        if (!m_forwardingWidget)
            m_forwardingWidget = new ForwardingWidget();
        widget = m_forwardingWidget;
    } else {
        if (!m_callWidget)
            m_callWidget = new CallWidget();
        widget = m_callWidget;
    }
    widget->setReferer(widgetId == 1);
    return widget;
}

QString CallApplet::title() const
{
    TRACE;
    return qtTrId(DcpCall::CallText);
}

Q_EXPORT_PLUGIN2(callapplet, CallApplet)

DcpBrief *CallApplet::constructBrief(int partId)
{
    Q_UNUSED(partId);
    TRACE;
    if (m_brief)
        return m_brief;
    m_brief = new CallBrief();
    return m_brief;
}
