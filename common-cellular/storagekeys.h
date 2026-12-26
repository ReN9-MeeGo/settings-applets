#ifndef STORAGEKEYS_H
#define STORAGEKEYS_H

namespace StorageKeys {

// Names after the constants of datacountersettings.h that StorageIf maps them to.
enum KeyId {
    RoamingPermission,
    RestrictedMode,
    RestrictedModeRoaming,
    HomeTxBytes,
    HomeRxBytes,
    HomePeriod,
    HomePeriodUi,
    HomeLastReset,
    RoamingTxBytes,
    RoamingRxBytes,
    RoamingPeriod,
    RoamingPeriodUi,
    RoamingLastReset
};

}

#endif
