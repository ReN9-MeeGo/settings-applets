#ifndef DISPLAYLANGBRIEF_H
#define DISPLAYLANGBRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class DisplayLangBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    DisplayLangBrief();
    virtual ~DisplayLangBrief() {}
    virtual QString valueText() const;

private:
    // members: see notes
};

#endif
