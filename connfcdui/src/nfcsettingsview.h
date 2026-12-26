#ifndef NFCSETTINGSVIEW_H
#define NFCSETTINGSVIEW_H

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class NfcAdapter;
class NfcSettingsViewPrivate;

class NfcSettingsView : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    NfcSettingsView(NfcAdapter *, QGraphicsItem *parent = 0);
    virtual ~NfcSettingsView();
    virtual void initWidget();

private:
    NfcSettingsViewPrivate *d_ptr;    // 0x1c
};

}

#endif
