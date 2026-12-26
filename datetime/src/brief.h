#ifndef BRIEF_H
#define BRIEF_H

#include <DcpBrief>

//! The entry of the applet in the list of the control panel.
class Brief : public DcpBrief    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit Brief(int partId);
    virtual ~Brief();

    virtual QString valueText() const;
    virtual QString titleText() const;
    virtual int widgetTypeID() const;

private:
    int partId;     // 0x8
};

#endif
