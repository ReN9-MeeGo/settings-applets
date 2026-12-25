#ifndef CALLWIDGET_H
#define CALLWIDGET_H

#include <DcpWidget>
#include "simchecker.h"

class ActionQueue;
class CallContainer;
class DrillDownListItem;
class MLabel;
class MLinearLayoutPolicy;
class QDBusInterface;
class QGraphicsWidget;

// main page of the call settings
class CallWidget : public DcpWidget    // sizeof 0x48
{
    Q_OBJECT

public:
    explicit CallWidget(QGraphicsWidget *parent = 0);
    virtual ~CallWidget() {}

    virtual void retranslateUi();

signals:
    void initFinished();
    void initContainers();

public slots:
    void barringPressed();
    void forwardingPressed();
    void activateSimPressed();
    void updateContainers(SimChecker::Status);
    void updateCallContainer();
    void initCellularIf();

private slots:
    void doWaitingCheckComplete(bool active, bool success);
    void doWaitingActivateComplete(bool success);
    void doWaitingCancelComplete(bool success);
    void pinQueryDone(bool);
    void doCallWidgetToggled(bool state);
    void doInitStarted();
    void doInitFinished();

private:
    void setCallWaiting(bool active);
    MWidget *infoWidget();
    MWidget *simItem();
    void initActions();
    QString infoText();

    MLinearLayoutPolicy *m_policy;     // 0x20
    MLabel *m_header;                  // 0x24
    CallContainer *m_callContainer;    // 0x28
    MLabel *m_infoWidget;              // 0x2c
    DrillDownListItem *m_simItem;      // 0x30
    SimChecker *m_simChecker;          // 0x34
    ActionQueue *m_actions;            // 0x38
    SimChecker::Status m_status;       // 0x3c, -1 until known
    QDBusInterface *m_pinQuery;        // 0x40
    bool m_initRunning;                // 0x44
};

#endif
