#ifndef BRIEF_H
#define BRIEF_H

#include <DcpBrief>

//! The entry of the applet in the list of the control panel.
class Brief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    Brief();

    virtual QString valueText() const;
    virtual QString titleText() const;
};

#endif
