#ifndef CALLWIDGET_H
#define CALLWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <DcpWidget>
#include "simchecker.h"

class QGraphicsWidget;

class CallWidget : public DcpWidget    // sizeof 0x48
{
    Q_OBJECT

public:
    explicit CallWidget(QGraphicsWidget *);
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

public:
    void setCallWaiting(bool);
    void infoWidget();    // ?
    void simItem();    // ?
    void initActions();    // ?
    void infoText();    // ?

private:
    // members: see notes
};

#endif
