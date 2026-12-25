#ifndef CALLTIMERSCONTAINER_H
#define CALLTIMERSCONTAINER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <CellularQt/CallTimers>
#include <MContainer>
#include <QDateTime>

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
    void updateTimers();
    void updateTimers(CallTimers::CallTimersInfo info);
    void clearTimers();
    void clearTimersAccepted();
    void resetDateChanged();

public:
    void createContent();    // ?

private:
    void *unknown_20[7];    // 0x20
    QDateTime member_3c;    // 0x3c
    // members: see notes
};

#endif
