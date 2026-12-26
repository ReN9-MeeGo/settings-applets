#ifndef INTERNETSETTINGSVIEW_P_H
#define INTERNETSETTINGSVIEW_P_H

#include <QObject>

class MButton;
class MLinearLayoutPolicy;

namespace ConnUi {

class DrillDownItem;
class InetSettingsModel;
class InternetSettingsView;
class OfflineMode;
class SimpleCheckBoxLabel;
class SwitchWlanOnConfirmation;

class InternetSettingsViewPrivate : public QObject    // sizeof 0x34
{
    Q_OBJECT

public:
    explicit InternetSettingsViewPrivate(InternetSettingsView *);
    virtual ~InternetSettingsViewPrivate();

public slots:
    void internetEnabledChanged(bool enabled);
    void internetEnabledToggled(bool toggled);
    void allowBackgroundConnectionsChanged(bool enabled);
    void allowBackgroundConnectionsRoamingChanged(bool enabled);
    void offlineQueryfinished(int result);

public:
    SimpleCheckBoxLabel *createAllowBackgroundConnectionsButton();
    SimpleCheckBoxLabel *createAllowBackgroundConnectionsRoamingButton();
    SimpleCheckBoxLabel *createInternetEnabledButton();
    DrillDownItem *createKnownNetworksButton();
    DrillDownItem *createDataCounterButton();
    DrillDownItem *createConnectToButton();
    DrillDownItem *createNewConnectionButton();

private:
    friend class InternetSettingsView;

    InternetSettingsView *q_ptr;
    InetSettingsModel *model;
    MButton *internetButton;
    MButton *backgroundButton;
    MButton *roamingButton;
    SimpleCheckBoxLabel *roamingLabel;
    MLinearLayoutPolicy *enabledPolicy;
    MLinearLayoutPolicy *disabledPolicy;
    bool ignoreToggle;
    OfflineMode *offlineMode;
    SwitchWlanOnConfirmation *confirmation;
};

}

#endif
