#include "settingsbrief.h"
#include <DcpWidgetTypes>

SettingsBrief::SettingsBrief()
{
}

SettingsBrief::~SettingsBrief()
{
}

QString SettingsBrief::titleText() const
{
    return qtTrId("qtn_devicelock_devicelock");
}

int SettingsBrief::widgetTypeID() const
{
    return DcpWidgetType::Label;
}
