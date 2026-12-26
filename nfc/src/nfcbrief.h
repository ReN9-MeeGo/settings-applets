#ifndef NFCBRIEF_H
#define NFCBRIEF_H

#include <DcpBrief>

namespace ConnUi {

class NfcBrief : public DcpBrief    // sizeof 0x8
{
    Q_OBJECT

public:
    explicit NfcBrief(int partId);
    virtual ~NfcBrief();
};

}

#endif
