#ifndef CALLCONTAINER_H
#define CALLCONTAINER_H

#include <MWidgetController>
#include <QList>
#include "cellularaction.h"

class ClirHandler;
class DrillDownListItem;
class MGConfItem;
class MLabel;
class MLinearLayoutPolicy;
class MWidget;
class SettingsItem;

// the settings of the call page that need a working SIM
class CallContainer : public MWidgetController    // sizeof 0x40
{
    Q_OBJECT

public:
    // position in the layout; the names are guesses
    enum WidgetIndex {
        CallWaitingIndex = 0,
        UncIndex = 1,
        ForwardingIndex = 2,
        ClirIndex = 3,
        ClipIndex = 4
    };

    explicit CallContainer(MWidget *parent = 0);
    virtual ~CallContainer();

    virtual void retranslateUi();
    void toggleCallWaiting(bool active);
    void initCallWaiting();
    void removeCallWaiting();
    void dismissClirWidget();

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

private:
    void updateInitPhase(CallContainer::WidgetIndex index);

    ClirHandler *m_clirHandler;         // 0x1c
    QGraphicsWidget *m_clirWidget;      // 0x20, owned by m_clirHandler
    MLabel *m_clipItem;                 // 0x24
    MLinearLayoutPolicy *m_policy;      // 0x28
    SettingsItem *m_callWaiting;        // 0x2c
    SettingsItem *m_unc;                // 0x30
    DrillDownListItem *m_forwarding;    // 0x34
    MGConfItem *m_uncConf;              // 0x38
    QList<WidgetIndex> m_initList;      // 0x3c, widgets that wait for the network
};

#endif
