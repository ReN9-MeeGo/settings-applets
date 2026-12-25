#ifndef CALLTIMERSCONTAINER_H
#define CALLTIMERSCONTAINER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <CellularQt/CallTimers>
#include <MContainer>

using namespace Cellular;

class QGraphicsItem;

class CallTimersContainer : public MContainer    // sizeof 0x40
{
    Q_OBJECT

public:
    explicit CallTimersContainer(QGraphicsItem *);
    virtual ~CallTimersContainer() {}
    virtual void retranslateUi();
    virtual void resetWidget();    // ?

private slots:
    void updateTimers(CallTimers::CallTimersInfo info = CallTimers::CallTimersInfo());
    void clearTimers();
    void clearTimersAccepted();
    void resetDateChanged();

public:
    void createContent();    // ?

private:
    // members: see notes
};

#endif
