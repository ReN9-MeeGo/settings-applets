#ifndef COUNTERSBRIEF_H
#define COUNTERSBRIEF_H

#include <DcpBrief>
#include <QString>

class CountersBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    CountersBrief();
    virtual ~CountersBrief() {}
    virtual QString valueText() const;
};

#endif
