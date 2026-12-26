#ifndef NFCOVERLAY_P_H
#define NFCOVERLAY_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class NfcOverlay;

class NfcOverlayPrivate : public QObject    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit NfcOverlayPrivate(NfcOverlay *);
    virtual ~NfcOverlayPrivate() {}

public slots:
    void updateWindowMask();
    void clearWindowMask();
    void show();
    void hide();

private:
    // members: see notes
};

}

#endif
