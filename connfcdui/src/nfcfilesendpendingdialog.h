#ifndef NFCFILESENDPENDINGDIALOG_H
#define NFCFILESENDPENDINGDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class NfcFileSendPendingDialog : public MMessageBox
{
    Q_OBJECT

public:
    NfcFileSendPendingDialog();
    virtual ~NfcFileSendPendingDialog();

private:
    // members: see notes
};

}

#endif
