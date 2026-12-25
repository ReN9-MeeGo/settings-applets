#ifndef CALLBRIEF_H
#define CALLBRIEF_H

#include <DcpBrief>
#include <QString>

class CallBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    CallBrief();
    virtual ~CallBrief() {}

    virtual QString valueText() const;
};

#endif
