#ifndef NETWORKAPPLET_H
#define NETWORKAPPLET_H

#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DataCounterWidget;
class DcpBrief;
class DcpWidget;
class MAction;
class NetworkWidget;
class SelectionWidget;

class NetworkApplet : public QObject, public DcpAppletIf    // sizeof 0x18
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    // the names are guesses, the values are not
    enum PageId {
        NetworkPage = 0,
        SelectionPage = 1,
        CountersPage = 2
    };

    virtual ~NetworkApplet() {}

    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems() { return QVector<MAction *>(); }
    virtual DcpBrief *constructBrief(int partId);

private:
    QPointer<NetworkWidget> m_networkWidget;        // 0xc
    QPointer<SelectionWidget> m_selectionWidget;    // 0x10
    QPointer<DataCounterWidget> m_counterWidget;    // 0x14
};

#endif
