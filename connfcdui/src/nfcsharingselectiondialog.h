#ifndef NFCSHARINGSELECTIONDIALOG_H
#define NFCSHARINGSELECTIONDIALOG_H

#include <MMessageBox>

namespace ConnUi {

class NfcSharingSelectionDialog : public MMessageBox
{
    Q_OBJECT

public:
    enum SelectionType { ImageSelection, ContactSelection };    // names from the text ids

public:
    explicit NfcSharingSelectionDialog(NfcSharingSelectionDialog::SelectionType);
    virtual ~NfcSharingSelectionDialog();
};

}

#endif
