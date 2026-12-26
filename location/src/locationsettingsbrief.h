#ifndef LOCATIONSETTINGSBRIEF_H
#define LOCATIONSETTINGSBRIEF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class LocationSettingsBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    LocationSettingsBrief();
    virtual ~LocationSettingsBrief() {}
    virtual QString valueText() const;

private:
    // members: see notes
};

#endif
