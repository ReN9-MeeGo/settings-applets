#include "locationsettingsbrief.h"

#include <QDebug>

LocationSettingsBrief::LocationSettingsBrief()
{
    qDebug() << "LocationSettingsBrief::LocationSettingsBrief() " << "\n";
}

QString LocationSettingsBrief::valueText() const
{
    qDebug() << "LocationSettingsBrief::valueText() " << "\n";
    return "";
}
