#ifndef NFCWIDGET_H
#define NFCWIDGET_H

#include <DcpWidget>
#include <QString>

class QGraphicsWidget;

namespace ConnUi {

class NfcAdapter;

class NfcWidget : public DcpWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    NfcWidget(NfcAdapter *adapter, QGraphicsWidget *parent = 0);
    virtual ~NfcWidget();
    virtual QString title() const;

private:
    void initWidget(NfcAdapter *adapter);
};

}

#endif
