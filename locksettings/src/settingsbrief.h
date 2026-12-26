#ifndef SETTINGSBRIEF_H
#define SETTINGSBRIEF_H

#include <DcpBrief>
#include <QString>

class SettingsBrief : public DcpBrief    // sizeof 0x8
{
public:
    SettingsBrief();
    virtual ~SettingsBrief();
    virtual int widgetTypeID() const;
    virtual QString titleText() const;
};

#endif
