#ifndef NFCFILESENDDIALOG_H
#define NFCFILESENDDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class NfcFileSendDialog : public MMessageBox
{
    Q_OBJECT

public:
    NfcFileSendDialog();
    virtual ~NfcFileSendDialog();

private:
    // members: see notes
};

}

#endif
