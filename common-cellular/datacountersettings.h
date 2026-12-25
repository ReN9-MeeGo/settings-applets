#ifndef DATACOUNTERSETTINGS_H
#define DATACOUNTERSETTINGS_H

#include <QString>

static const QString RoamingPermission = "/system/osso/connectivity/network_type/GPRS/gprs_roaming_permission";
static const QString RestrictedMode = "/system/osso/connectivity/network_type/restricted_mode";
static const QString RestrictedModeRoaming = "/system/osso/connectivity/network_type/restricted_mode_roaming";
static const QString TransferPath = "/cellui/settings/datacounter/transfer/";
static const QString GeneralPath = "/cellui/settings/datacounter/general/";
static const QString RoamingTxBytes = TransferPath + "gprs_roaming_tx_bytes";
static const QString HomeTxBytes = TransferPath + "gprs_home_tx_bytes";
static const QString RoamingRxBytes = TransferPath + "gprs_roaming_rx_bytes";
static const QString HomeRxBytes = TransferPath + "gprs_home_rx_bytes";
static const QString HomeLastReset = GeneralPath + "gprs_home_last_reset";
static const QString RoamingLastReset = GeneralPath + "gprs_roaming_last_reset";
static const QString HomePeriod = GeneralPath + "gprs_home_notification_period";
static const QString RoamingPeriod = GeneralPath + "gprs_roaming_notification_period";
static const QString HomePeriodUi = GeneralPath + "gprs_home_notification_period_UI";
static const QString RoamingPeriodUi = GeneralPath + "gprs_roaming_notification_period_UI";

#endif
