#ifndef DISPLAYLANGAPPLET_H
#define DISPLAYLANGAPPLET_H

#include <DcpAppletIf>
#include <QObject>

class DisplayLangApplet : public QObject, public DcpAppletIf    // sizeof 0xc
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual void init();
    virtual MSheet *constructSheet(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);
};

#endif
