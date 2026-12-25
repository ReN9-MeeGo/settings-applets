#ifndef CALLBRIEF_H
#define CALLBRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class CallBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    CallBrief();
    virtual ~CallBrief() {}
    virtual QString valueText() const;

private:
    // members: see notes
};

#endif
