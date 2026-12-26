#ifndef NFCWIDGET_H
#define NFCWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class NfcAdapter;

class NfcWidget : public DcpWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    NfcWidget(NfcAdapter *, QGraphicsWidget *);
    virtual ~NfcWidget();
    virtual QString title() const;

public:
    void initWidget(NfcAdapter *);    // ?

private:
    // members: see notes
};

}

#endif
