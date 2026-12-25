#ifndef BRIEF_H
#define BRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class Brief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    Brief();
    virtual ~Brief() {}
    virtual QString valueText() const;
    virtual QString titleText() const;

private:
    // members: see notes
};

#endif
