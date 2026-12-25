#ifndef APPLET_H
#define APPLET_H

#include "viewid.h"
#include <DcpAppletIf>
#include <QObject>

class Applet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    Applet();

    virtual void init();
    virtual DcpStylableWidget *constructStylableWidget(int widgetId);
    virtual MSheet *constructSheet(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);
    virtual int partID(const QString &partStr);

private slots:
    void refererToChangeWidgetSlot(View::Id referer);

private:
    int currentView;    // 0xc
    int referer;        // 0x10, never read
};

#endif
