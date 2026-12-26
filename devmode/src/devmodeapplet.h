#ifndef DEVMODEAPPLET_H
#define DEVMODEAPPLET_H

#include <DcpAppletIf>
#include <QObject>

class DevModeApplet : public QObject, public DcpAppletIf    // sizeof 0xc
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);
};

#endif
