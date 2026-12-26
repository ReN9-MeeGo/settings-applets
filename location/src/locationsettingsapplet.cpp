#include "locationsettingsapplet.h"

#include "locationsettingsbrief.h"
#include "locationsettingswidget.h"

#include <MAction>
#include <MLibrary>
#include <QDebug>
#include <iostream>

M_LIBRARY

DcpStylableWidget *LocationSettingsApplet::constructStylableWidget(int widgetId)
{
    qDebug() << "LocationSettingsApplet::constructStylableWidget( widgetId = " << widgetId << " ) " << "\n";
    switch (widgetId) {
    case 0:
        return pageMain();
    default:
        qDebug() << "Page Unknown";
        return 0;
    }
}

DcpBrief *LocationSettingsApplet::constructBrief(int partId)
{
    qDebug() << "LocationSettingsApplet::constructBrief( partId = " << partId << " ) " << "\n";
    m_brief = new LocationSettingsBrief;
    return m_brief;
}

void LocationSettingsApplet::init()
{
    qDebug() << "LocationSettingsApplet::init() " << "\n";
}

QVector<MAction *> LocationSettingsApplet::viewMenuItems()
{
    qDebug() << "LocationSettingsApplet::viewMenuItems() " << "\n";
    QVector<MAction *> items;
    return items;
}

void LocationSettingsApplet::activate()
{
    qDebug() << "LocationSettingsApplet::activate() " << "\n";
    if (m_brief)
        m_brief->activate();
}

QString LocationSettingsApplet::title() const
{
    qDebug() << "LocationSettingsApplet::title() " << "\n";
    return qtTrId("qtn_locfw_positioning");
}

LocationSettingsWidget *LocationSettingsApplet::pageMain()
{
    qDebug() << "LocationSettingsApplet::pageMain() " << "\n";
    return new LocationSettingsWidget(0);
}

Q_EXPORT_PLUGIN2(locationsettingsapplet, LocationSettingsApplet)
