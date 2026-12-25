#ifndef SIMBRIEF_H
#define SIMBRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class SimBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    SimBrief();
    virtual ~SimBrief() {}
    virtual QString valueText() const;

private:
    // members: see notes
};

#endif
