#ifndef INTERNETBRIEF_H
#define INTERNETBRIEF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpBrief>

namespace ConnUi {

class InternetBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit InternetBrief(int);
    virtual ~InternetBrief();

private:
    // members: see notes
};

}

#endif
