#ifndef APPLET_H
#define APPLET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpAppletIf>
#include <QObject>
#include <QString>
#include <QVector>
#include "viewid.h"

class DcpBrief;
class DcpStylableWidget;
class MAction;
class MSheet;

class Applet : public QObject, public DcpAppletIf
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~Applet() {}
    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int);
    virtual MSheet *constructSheet(int);
    virtual QString title() const;
    virtual QVector <MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);
    virtual int partID(const QString &);

private slots:
    void refererToChangeWidgetSlot(View::Id);

private:
    // members: see notes
};

#endif
