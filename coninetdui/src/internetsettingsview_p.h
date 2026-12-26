#ifndef INTERNETSETTINGSVIEW_P_H
#define INTERNETSETTINGSVIEW_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class InternetSettingsView;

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
    void createAllowBackgroundConnectionsButton();    // ?
    void createAllowBackgroundConnectionsRoamingButton();    // ?
    void createInternetEnabledButton();    // ?
    void createKnownNetworksButton();    // ?
    void createDataCounterButton();    // ?
    void createConnectToButton();    // ?
    void createNewConnectionButton();    // ?

private:
    // members: see notes
};

}

#endif
