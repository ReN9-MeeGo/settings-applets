#ifndef NFCSETTINGSVIEW_H
#define NFCSETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class NfcAdapter;

class NfcSettingsView : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    NfcSettingsView(NfcAdapter *, QGraphicsItem *parent = 0);
    virtual ~NfcSettingsView();
    virtual void initWidget();    // ?

private:
    class NfcSettingsViewPrivate *d_ptr;    // 0x1c
};

}

#endif
