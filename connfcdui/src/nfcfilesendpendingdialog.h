#ifndef NFCFILESENDPENDINGDIALOG_H
#define NFCFILESENDPENDINGDIALOG_H

#include <MMessageBox>

namespace ConnUi {

class NfcFileSendPendingDialog : public MMessageBox
{
    Q_OBJECT

public:
    NfcFileSendPendingDialog();
    virtual ~NfcFileSendPendingDialog();
};

}

#endif
