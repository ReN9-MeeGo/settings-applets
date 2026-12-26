#ifndef NFCAPPLET_H
#define NFCAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

namespace ConnUi {

class NfcAdapter;

class NfcApplet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    NfcApplet();
    virtual ~NfcApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

private:
    DcpWidget *mainPage();

    QPointer<DcpWidget> widget;    // 0xc
    NfcAdapter *adapter;    // 0x10
};

}

#endif
