#ifndef NFCTAGNOTSUPPORTEDDIALOG_H
#define NFCTAGNOTSUPPORTEDDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class NfcTagNotSupportedDialog : public MMessageBox
{
    Q_OBJECT
    // moc: enum ErrorType { UnsupportedTagError = 0, EmptyTagError = 1 }

public:
    enum ErrorType { ErrorType_0 };    // values unknown

public:
    explicit NfcTagNotSupportedDialog(NfcTagNotSupportedDialog::ErrorType);
    virtual ~NfcTagNotSupportedDialog() {}

private:
    // members: see notes
};

}

#endif
