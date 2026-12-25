#ifndef NETWORKBRIEF_H
#define NETWORKBRIEF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpBrief>

class NetworkBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    NetworkBrief();
    virtual ~NetworkBrief();
    virtual int widgetTypeID() const;

private:
    // members: see notes
};

#endif
