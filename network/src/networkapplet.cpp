#include "networkapplet.h"

#include <MLibrary>
#include <QtPlugin>
#include "datacounterwidget.h"
#include "dcpnetwork.h"
#include "networkbrief.h"
#include "networkwidget.h"
#include "selectionwidget.h"

M_LIBRARY

Q_EXPORT_PLUGIN2(networkapplet, NetworkApplet)

void NetworkApplet::init()
{
}

DcpWidget *NetworkApplet::constructWidget(int widgetId)
{
    DcpWidget *widget = 0;
    switch (widgetId) {
    case SelectionPage:
        if (!m_selectionWidget)
            m_selectionWidget = new SelectionWidget();
        widget = m_selectionWidget;
        break;
    case CountersPage:
        if (!m_counterWidget)
            m_counterWidget = new DataCounterWidget(true);
        widget = m_counterWidget;
        break;
    default:
        if (!m_networkWidget)
            m_networkWidget = new NetworkWidget();
        widget = m_networkWidget;
        widgetId = NetworkPage;
        break;
    }
    widget->setReferer(widgetId);
    return widget;
}

QString NetworkApplet::title() const
{
    return qtTrId(DcpNetwork::PhoneNetworkText);
}

DcpBrief *NetworkApplet::constructBrief(int partId)
{
    Q_UNUSED(partId);
    return new NetworkBrief();
}
