#ifndef NFCENABLEDIALOG_H
#define NFCENABLEDIALOG_H

#include <MMessageBox>
#include <QString>

namespace ConnUi {

class NfcEnableDialog : public MMessageBox    // sizeof 0x1c
{
    Q_OBJECT

public:
    NfcEnableDialog();
    virtual ~NfcEnableDialog() {}
    virtual QString title() const;
    virtual QString text() const;
};

}

#endif
