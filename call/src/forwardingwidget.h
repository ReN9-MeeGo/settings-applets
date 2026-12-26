#ifndef FORWARDINGWIDGET_H
#define FORWARDINGWIDGET_H

#include <DcpWidget>
#include <QString>
#include "cellularaction.h"

class ActionQueue;
class ForwardingContainer;
class MLabel;
class MLinearLayoutPolicy;
class QGraphicsWidget;

// call forwarding page
class ForwardingWidget : public DcpWidget    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit ForwardingWidget(QGraphicsWidget *parent = 0);
    virtual ~ForwardingWidget() {}
    virtual void retranslateUi();
    virtual bool back();

signals:
    void initFinished();
    void initContainer();

private slots:
    void doCheckCompleted(CellularAction::DivertType divertType, bool active, const QString &number, int delay, bool success);
    void doActivateCompleted(bool success, CellularAction action);
    void doCancelCompleted(bool success, CellularAction action);
    void doDeactivateDivert(CellularAction::DivertType divertType);
    void doActivateDivert(CellularAction::DivertType divertType, const QString &number, int delay);
    void doInitStarted();
    void doInitFinished();

public slots:
    void checkConditionalDivertStates();
    void checkUnconditionalDivertState();

private slots:
    void initActions();

private:
    MLinearLayoutPolicy *m_policy;       // 0x20, only cleared
    MLabel *m_header;                    // 0x24
    void *m_unused;                      // 0x28, never touched
    ForwardingContainer *m_container;    // 0x2c
    ActionQueue *m_actions;              // 0x30
    bool m_initRunning;                  // 0x34, not cleared in the constructor
};

#endif
