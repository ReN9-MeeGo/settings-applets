#ifndef NFCENABLEDIALOG_H
#define NFCENABLEDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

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

private:
    // members: see notes
};

}

#endif
