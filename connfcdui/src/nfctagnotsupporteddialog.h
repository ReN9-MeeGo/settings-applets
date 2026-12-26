#ifndef NFCTAGNOTSUPPORTEDDIALOG_H
#define NFCTAGNOTSUPPORTEDDIALOG_H

#include <MMessageBox>

namespace ConnUi {

class NfcTagNotSupportedDialog : public MMessageBox
{
    Q_OBJECT
    Q_ENUMS(ErrorType)

public:
    enum ErrorType { UnsupportedTagError = 0, EmptyTagError = 1 };

public:
    explicit NfcTagNotSupportedDialog(NfcTagNotSupportedDialog::ErrorType);
    virtual ~NfcTagNotSupportedDialog() {}
};

}

#endif
