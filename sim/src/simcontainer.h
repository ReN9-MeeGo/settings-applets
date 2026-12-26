#ifndef SIMCONTAINER_H
#define SIMCONTAINER_H

#include <MWidgetController>
#include <QPointer>
#include <QString>
#include "drilldownlistitem.h"
#include "infowidget.h"
#include "settingsitem.h"

class MWidget;
class QGraphicsLinearLayout;

// The items of the page; an item is created when it is shown for the first time.
class SimContainer : public MWidgetController    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit SimContainer(MWidget *parent = 0);
    virtual ~SimContainer();

    void showErrorItem(const QString &text);
    void showActivateSimItem(bool show);
    void showUnlockSimItem(bool show);
    void showPinRequestItem(bool show);
    void setPinRequestState(bool enabled);
    bool pinSwitchState();

signals:
    void activationRequested();
    void unlockRequested();
    void pinRequestToggled(bool);
    void changePinRequested();

protected:
    virtual void retranslateUi();

private:
    void removeItem(MWidget *item);
    int itemIndex(MWidget *item);

    QPointer<InfoWidget> m_errorItem;             // 0x1c
    QPointer<DrillDownListItem> m_activateItem;   // 0x20
    QPointer<DrillDownListItem> m_unlockItem;     // 0x24
    QPointer<DrillDownListItem> m_changePinItem;  // 0x28
    QPointer<SettingsItem> m_pinRequestItem;      // 0x2c
    QGraphicsLinearLayout *m_layout;              // 0x30
};

#endif
