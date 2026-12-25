#ifndef DISPLAYLANGAPPLET_H
#define DISPLAYLANGAPPLET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>

class DcpBrief;
class MAction;
class MSheet;

class DisplayLangApplet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~DisplayLangApplet() {}
    virtual void init();
    virtual MSheet *constructSheet(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

private:
    // members: see notes
};

#endif
