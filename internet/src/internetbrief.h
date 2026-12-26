#ifndef INTERNETBRIEF_H
#define INTERNETBRIEF_H

#include <DcpBrief>

namespace ConnUi {

class InternetBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit InternetBrief(int);
    virtual ~InternetBrief();
};

}

#endif
