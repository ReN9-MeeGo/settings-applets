#ifndef NFCSETTINGSVIEW_H
#define NFCSETTINGSVIEW_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class NfcAdapter;

class NfcSettingsView : public MWidget
{
    Q_OBJECT

public:
    NfcSettingsView(NfcAdapter *, QGraphicsItem *);
    virtual ~NfcSettingsView();
    virtual void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
