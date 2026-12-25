#ifndef COUNTERSAPPLET_H
#define COUNTERSAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class CountersBrief;
class DataCounterWidget;
class DcpBrief;
class DcpWidget;
class MAction;

class CountersApplet : public QObject, public DcpAppletIf    // sizeof 0x14
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    virtual ~CountersApplet() {}
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems() { return QVector<MAction *>(); }
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<DataCounterWidget> m_widget;    // 0xc
    CountersBrief *m_brief;                  // 0x10
};

#endif
