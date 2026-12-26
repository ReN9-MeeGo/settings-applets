#ifndef NETWORKBRIEF_H
#define NETWORKBRIEF_H

#include <DcpBrief>

class NetworkBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    NetworkBrief();
    virtual ~NetworkBrief();

    virtual int widgetTypeID() const;
};

#endif
