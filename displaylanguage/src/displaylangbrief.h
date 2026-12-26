#ifndef DISPLAYLANGBRIEF_H
#define DISPLAYLANGBRIEF_H

#include <DcpBrief>

//! The entry of the applet in the list of the control panel.
class DisplayLangBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    DisplayLangBrief();

    virtual QString valueText() const;
};

#endif
