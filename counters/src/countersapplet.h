#ifndef COUNTERSAPPLET_H
#define COUNTERSAPPLET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;

class CountersApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~CountersApplet() {}
    virtual void init();
    virtual DcpWidget *constructWidget(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems() { return QVector<MAction *>(); }    // body is a guess
    virtual DcpBrief *constructBrief(int);

private:
    QPointer<QObject> widget;    // 0xc, name and type are guesses
};

#endif
