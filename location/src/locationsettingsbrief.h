#ifndef LOCATIONSETTINGSBRIEF_H
#define LOCATIONSETTINGSBRIEF_H

#include <DcpBrief>
#include <QString>

class LocationSettingsBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    LocationSettingsBrief();
    virtual QString valueText() const;
};

#endif
