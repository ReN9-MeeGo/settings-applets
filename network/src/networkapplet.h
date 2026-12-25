#ifndef NETWORKAPPLET_H
#define NETWORKAPPLET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

class NetworkApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~NetworkApplet() {}
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems() { return QVector<MAction *>(); }    // body is a guess
    virtual DcpBrief *constructBrief(int);

private:
    QPointer<QObject> member_c;    // 0xc, real type unknown
    QPointer<QObject> member_10;    // 0x10, real type unknown
    QPointer<QObject> member_14;    // 0x14, real type unknown
    // members: see notes
};

#endif
