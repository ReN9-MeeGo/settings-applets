#ifndef CALLCONTAINER_H
#define CALLCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetController>
#include "cellularaction.h"

class MWidget;

class CallContainer : public MWidgetController    // sizeof 0x40
{
    Q_OBJECT

public:
    enum WidgetIndex { WidgetIndex_0 };    // values unknown

public:
    explicit CallContainer(MWidget *);
    virtual ~CallContainer();
    virtual void retranslateUi();

signals:
    void callWidgetToggled(bool);
    void initDone();
    void forwardingReleased();

public slots:
    void checkStarted();
    void initClirWidget(CellularIfConstants::ClirStatus, CellularIfConstants::SSError);
    void initClipWidget(bool, CellularIfConstants::SSError);

private slots:
    void callWaitingToggled(bool state);
    void uncToggled(bool enabled);
    void uncValueChanged();
    void clirChanged();

public:
    void toggleCallWaiting(bool);    // ?
    void initCallWaiting();    // ?
    void removeCallWaiting();    // ?
    void dismissClirWidget();    // ?
    void updateInitPhase(CallContainer::WidgetIndex);    // ?

private:
    // members: see notes
};

#endif
