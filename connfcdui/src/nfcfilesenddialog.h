#ifndef NFCFILESENDDIALOG_H
#define NFCFILESENDDIALOG_H

#include <MMessageBox>

namespace ConnUi {

class NfcFileSendDialog : public MMessageBox
{
    Q_OBJECT

public:
    NfcFileSendDialog();
    virtual ~NfcFileSendDialog();
};

}

#endif
