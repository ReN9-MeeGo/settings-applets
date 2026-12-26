#ifndef NFCSHARINGSELECTIONDIALOG_H
#define NFCSHARINGSELECTIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MMessageBox>

namespace ConnUi {

class NfcSharingSelectionDialog : public MMessageBox
{
    Q_OBJECT

public:
    enum SelectionType { SelectionType_0 };    // values unknown

public:
    explicit NfcSharingSelectionDialog(NfcSharingSelectionDialog::SelectionType);
    virtual ~NfcSharingSelectionDialog();

private:
    // members: see notes
};

}

#endif
