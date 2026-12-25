#ifndef BRIEF_H
#define BRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>
#include <QString>

class Brief : public DcpBrief    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit Brief(int);
    virtual ~Brief();
    virtual int widgetTypeID() const;
    virtual QString valueText() const;
    virtual QString titleText() const;

private:
    // members: see notes
};

#endif
