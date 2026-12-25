#ifndef SIMAPPLET_H
#define SIMAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DcpWidget;
class MAction;
class SimBrief;
class SimWidget;

class SimApplet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~SimApplet() {}

    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual SimWidget *pageMain();
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems() { return QVector<MAction *>(); }
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<SimWidget> m_widget;    // 0xc
    SimBrief *m_brief;               // 0x10
};

#endif
