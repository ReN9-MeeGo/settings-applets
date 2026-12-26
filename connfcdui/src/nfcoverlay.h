#ifndef NFCOVERLAY_H
#define NFCOVERLAY_H

#include <MWindow>

namespace ConnUi {

class NfcOverlayPrivate;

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
    NfcOverlayPrivate *d_ptr;    // 0x18
};

}

#endif
