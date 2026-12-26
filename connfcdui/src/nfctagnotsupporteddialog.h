#ifndef NFCTAGNOTSUPPORTEDDIALOG_H
#define NFCTAGNOTSUPPORTEDDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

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

private:
    // members: see notes
};

}

#endif
