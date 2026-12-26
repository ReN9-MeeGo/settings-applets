#ifndef CALLTIMERSCONTAINER_H
#define CALLTIMERSCONTAINER_H

#include <CellularQt/CallTimers>
#include <MContainer>
#include <QDateTime>

class MButton;
class MGConfItem;
class MWidgetController;
class SettingsItem;

using namespace Cellular;

// Duration of the calls, with a button to clear it.
class CallTimersContainer : public MContainer    // sizeof 0x40
{
    Q_OBJECT

public:
    explicit CallTimersContainer(QGraphicsItem *parent);
    virtual ~CallTimersContainer() {}

protected:
    virtual void retranslateUi();
    virtual MWidgetController *resetWidget();

private slots:
    void updateTimers();
    void updateTimers(CallTimers::CallTimersInfo info);
    void clearTimers();
    void clearTimersAccepted();
    void resetDateChanged();

private:
    void createContent();

    void *m_unused;                // 0x1c, never read or written
    SettingsItem *m_dialled;       // 0x20
    SettingsItem *m_received;      // 0x24
    SettingsItem *m_all;           // 0x28
    SettingsItem *m_resetItem;     // 0x2c
    MButton *m_resetButton;        // 0x30
    CallTimers *m_timers;          // 0x34
    MGConfItem *m_resetDateConf;   // 0x38
    QDateTime m_resetDate;         // 0x3c
};

#endif
