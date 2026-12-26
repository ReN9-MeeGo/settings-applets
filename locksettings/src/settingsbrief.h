#ifndef SETTINGSBRIEF_H
#define SETTINGSBRIEF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class SettingsBrief : public DcpBrief
{

public:
    virtual ~SettingsBrief();
    virtual int widgetTypeID() const;
    virtual QString titleText() const;

private:
    // members: see notes
};

#endif
