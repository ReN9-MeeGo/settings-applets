#ifndef COUNTERSAPPLET_H
#define COUNTERSAPPLET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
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
    virtual QVector <MAction *> viewMenuItems() { return QVector<MAction *>(0); }    // body is a guess
    virtual DcpBrief *constructBrief(int);

private:
    // members: see notes
};

#endif
