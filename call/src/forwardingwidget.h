#ifndef FORWARDINGWIDGET_H
#define FORWARDINGWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include <QString>
#include "cellularaction.h"

class QGraphicsWidget;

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
    // members: see notes
};

#endif
