#ifndef NFCPAIRINGDIALOG_H
#define NFCPAIRINGDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class NfcPairingDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit NfcPairingDialog(unsigned int);
    virtual ~NfcPairingDialog();

private:
    // members: see notes
};

}

#endif
