#ifndef COUNTERSBRIEF_H
#define COUNTERSBRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class CountersBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    CountersBrief();
    virtual ~CountersBrief() {}
    virtual QString valueText() const;

private:
    // members: see notes
};

#endif
