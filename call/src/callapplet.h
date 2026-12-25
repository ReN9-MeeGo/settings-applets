#ifndef CALLAPPLET_H
#define CALLAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class CallBrief;
class CallWidget;
class DcpBrief;
class DcpWidget;
class ForwardingWidget;
class MAction;

class CallApplet : public QObject, public DcpAppletIf    // sizeof 0x18
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~CallApplet() {}

    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems() { return QVector<MAction *>(); }
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<CallWidget> m_callWidget;                // 0xc
    QPointer<ForwardingWidget> m_forwardingWidget;    // 0x10
    CallBrief *m_brief;                               // 0x14
};

#endif
