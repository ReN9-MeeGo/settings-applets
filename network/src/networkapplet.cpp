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
    DcpWidget *widget;
    if (widgetId == CountersPage) {
        widget = m_counterWidget;
        if (!widget) {
            m_counterWidget = new DataCounterWidget(true);
            widget = m_counterWidget;
        }
    } else if (widgetId == SelectionPage) {
        widget = m_selectionWidget;
        if (!widget) {
            m_selectionWidget = new SelectionWidget();
            widget = m_selectionWidget;
        }
    } else {
        widget = m_networkWidget;
        if (!widget) {
            m_networkWidget = new NetworkWidget();
            widget = m_networkWidget;
        }
        widgetId = NetworkPage;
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
