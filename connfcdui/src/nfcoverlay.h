#ifndef NFCOVERLAY_H
#define NFCOVERLAY_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWindow>

namespace ConnUi {

class NfcOverlay : public MWindow
{
    Q_OBJECT

public:
    NfcOverlay();
    virtual ~NfcOverlay();
    virtual void enterDisplayEvent();

public slots:
    void showIndication();
    void hideIndication();

private:
    // members: see notes
};

}

#endif
