#ifndef NFCPAIRINGDIALOG_H
#define NFCPAIRINGDIALOG_H

#include <MMessageBox>

namespace ConnUi {

class NfcPairingDialog : public MMessageBox
{
    Q_OBJECT

public:
    explicit NfcPairingDialog(unsigned int);
    virtual ~NfcPairingDialog();
};

}

#endif
