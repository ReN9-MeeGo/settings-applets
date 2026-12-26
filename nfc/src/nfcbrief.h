#ifndef NFCBRIEF_H
#define NFCBRIEF_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpBrief>

namespace ConnUi {

class NfcBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit NfcBrief(int);
    virtual ~NfcBrief();

private:
    // members: see notes
};

}

#endif
