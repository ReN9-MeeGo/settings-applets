#ifndef MYNOKIAAPPLET_H
#define MYNOKIAAPPLET_H

#include <QObject>
#include <QPointer>
#include <DcpAppletIf>

class MyNokiaWidget;

//! "My Nokia" settings applet.
class Q_DECL_EXPORT MyNokiaApplet : public QObject, public DcpAppletIf // sizeof 0x10
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    MyNokiaApplet();
    virtual ~MyNokiaApplet();

    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<MyNokiaWidget> widget;     // 0xc
};

#endif
