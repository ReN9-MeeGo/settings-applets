#ifndef SIMBRIEF_H
#define SIMBRIEF_H

#include <DcpBrief>
#include <QString>

class SimBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    SimBrief();
    virtual ~SimBrief() {}

    virtual QString valueText() const;
};

#endif
