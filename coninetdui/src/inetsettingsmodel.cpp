#include "inetsettingsmodel.h"
#include "inetsettingsmodel_p.h"
#include <connectivitysettings.h>
#include <QStringList>

namespace ConnUi {

#define AUTO_CONNECT "auto_connect"
#define RESTRICTED_MODE "restricted_mode"
#define RESTRICTED_MODE_ROAMING "restricted_mode_roaming"
#define WLAN_TX_POWER "wlan_tx_power"

int InetSettingsModelPrivate::refCount = 0;
InetSettingsModelPrivate *InetSettingsModelPrivate::globalInstance = 0;

void InetSettingsModel::setAllowBackgroundConnections(bool enabled)
{
    if (enabled != allowBackgroundConnections()) {
        int error = d_ptr->networkSettings->set(RESTRICTED_MODE, !enabled);
        if (error) {
            qWarning("Couldn't set %s, error=%i", RESTRICTED_MODE, error);
        }
        d_ptr->valueChanged(RESTRICTED_MODE_ROAMING);
    }
}

void InetSettingsModelPrivate::valueChanged(const QString &key)
{
    ConnectivitySettings *settings = qobject_cast<ConnectivitySettings *>(sender());
#ifndef NON_MATCHING
    if (settings != networkSettings) {
#else
    // no sender: called from setAllowBackgroundConnections()
    if (settings && settings != networkSettings) {
#endif
        return;
    }
    if (key == AUTO_CONNECT) {
        foreach (InetSettingsModel *model, models) {
            emit model->keepMeConnectedChanged(model->keepMeConnected());
        }
    } else if (key == RESTRICTED_MODE) {
        foreach (InetSettingsModel *model, models) {
            emit model->allowBackgroundConnectionsChanged(model->allowBackgroundConnections());
            emit model->allowBackgroundConnectionsRoamingChanged(model->allowBackgroundConnectionsRoaming());
        }
    } else if (key == RESTRICTED_MODE_ROAMING) {
        foreach (InetSettingsModel *model, models) {
            emit model->allowBackgroundConnectionsRoamingChanged(model->allowBackgroundConnectionsRoaming());
        }
    }
}

InetSettingsModel::InetSettingsModel(QObject *parent)
    : QObject(parent),
      d_ptr(InetSettingsModelPrivate::globalInstance)
{
    if (!d_ptr) {
        InetSettingsModelPrivate::refCount = 1;
        InetSettingsModelPrivate::globalInstance = new InetSettingsModelPrivate;
        d_ptr = InetSettingsModelPrivate::globalInstance;
    } else {
        InetSettingsModelPrivate::refCount++;
    }
    d_ptr->models.append(this);
}

void InetSettingsModelPrivate::internetEnabledChanged(bool enabled)
{
    foreach (InetSettingsModel *model, models) {
        emit model->internetEnabledChanged(enabled);
    }
}

InetSettingsModel::~InetSettingsModel()
{
    d_ptr->models.removeAll(this);
    if (--InetSettingsModelPrivate::refCount <= 0) {
        if (InetSettingsModelPrivate::globalInstance) {
            delete InetSettingsModelPrivate::globalInstance;
            InetSettingsModelPrivate::globalInstance = 0;
        }
        InetSettingsModelPrivate::refCount = 0;
    }
    d_ptr = 0;
}

void InetSettingsModel::setAllowBackgroundConnectionsRoaming(bool enabled)
{
    if (enabled != allowBackgroundConnectionsRoaming()) {
        int error = d_ptr->networkSettings->set(RESTRICTED_MODE_ROAMING, !enabled);
        if (error) {
            qWarning("Couldn't set %s, error=%i", RESTRICTED_MODE_ROAMING, error);
        }
    }
}

bool InetSettingsModel::allowBackgroundConnectionsRoaming() const
{
    bool allowed = allowBackgroundConnections();
    if (allowed) {
        allowed = !d_ptr->networkSettings->get(RESTRICTED_MODE_ROAMING).toBool();
    }
    return allowed;
}

void InetSettingsModel::setWlanTxPower(TxPower txPower)
{
    setWlanTxPower(int(txPower));
}

void InetSettingsModel::setWlanTxPower(int txPower)
{
    int value = txPower == TxPower10mw ? 4 : 8;
    if (txPower != wlanTxPower()) {
        int error = d_ptr->wlanSettings->set(WLAN_TX_POWER, value);
        if (error) {
            qWarning("Couldn't set %s, error=%i", WLAN_TX_POWER, error);
        }
    }
}

void InetSettingsModel::setKeepMeConnected(bool enabled)
{
    if (enabled != keepMeConnected()) {
        QStringList types;
        if (enabled) {
            types << "*";
        }
        int error = d_ptr->networkSettings->set(AUTO_CONNECT, types);
        if (error) {
            qWarning("Couldn't set %s, error=%i", AUTO_CONNECT, error);
        }
    }
}

bool InetSettingsModel::keepMeConnected() const
{
    QStringList types = d_ptr->networkSettings->get(AUTO_CONNECT).toStringList();
    return types.size() != 0;
}

bool InetSettingsModel::allowBackgroundConnections() const
{
    return !d_ptr->networkSettings->get(RESTRICTED_MODE).toBool();
}

InetSettingsModel::TxPower InetSettingsModel::wlanTxPower() const
{
    return d_ptr->wlanSettings->get(WLAN_TX_POWER).toInt() == 4 ? TxPower10mw : TxPower100mw;
}

InetSettingsModelPrivate::InetSettingsModelPrivate()
    : QObject(0),
      networkSettings(0),
      wlanSettings(0),
      wlanState(RadioState::WLAN)
{
    networkSettings = new ConnectivitySettings(ConnectivitySettings::NetworkType);
    connect(networkSettings, SIGNAL(valueChanged(QString)), this, SLOT(valueChanged(QString)));
    wlanSettings = new ConnectivitySettings(ConnectivitySettings::Connection);
    connect(wlanSettings, SIGNAL(valueChanged(QString)), this, SLOT(valueChanged(QString)));
    connect(&wlanState, SIGNAL(enabledChanged(bool)), this, SLOT(internetEnabledChanged(bool)));
}

InetSettingsModelPrivate::~InetSettingsModelPrivate()
{
    delete networkSettings;
    delete wlanSettings;
}

void InetSettingsModel::setInternetEnabled(bool enabled)
{
    if (enabled != internetEnabled()) {
        d_ptr->wlanState.setEnabled(enabled);
    }
}

bool InetSettingsModel::internetEnabled() const
{
    return d_ptr->wlanState.enabled();
}

}
