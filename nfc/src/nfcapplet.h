#ifndef NFCAPPLET_H
#define NFCAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

namespace ConnUi {

class NfcApplet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    NfcApplet();
    virtual ~NfcApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

public:
    void mainPage();    // ?

private:
    // members: see notes
};

}

#endif
