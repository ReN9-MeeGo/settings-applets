#ifndef SHARED_SETTINGS_H
#define SHARED_SETTINGS_H

// Keys of the devicelock settings, in the order of the binary. The SDK has a header of this name with three keys less;
// the names here follow it where the string does not give them.

#include <QLatin1String>

namespace PasswordStr {
static const QLatin1String Category("Password");
static const QLatin1String PasswordControler("Password::PasswordControler");
static const QLatin1String PasswordSettings("Password::PasswordSettings");
static const QLatin1String VerifyAndChange("Password::VerifyAndChange");
static const QLatin1String EncryptedPassword("Password::EncryptedPassword");
static const QLatin1String History("Password::History");
static const QLatin1String FailedAttempts("Password::FailedAttempts");
static const QLatin1String FailedAttemptsLeft("Password::FailedAttemptsLeft");
static const QLatin1String PasswordSalt("Password::PasswordSalt");
static const QLatin1String SSOPassword("Password::SSOPassword");
static const QLatin1String PasswordHash("Password::PasswordHash");
static const QLatin1String IsPasswordSet("Password::IsPasswordSet");
static const QLatin1String PasswordLength("Password::PasswordLength");
static const QLatin1String IsPasswordSimple("Password::IsPasswordSimple");
static const QLatin1String IsPasswordNumeric("Password::IsPasswordNumeric");
static const QLatin1String IsPasswordAlphaNumeric("Password::IsPasswordAlphaNumeric");
static const QLatin1String PasswordNumericState("Password::PasswordNumericState");
static const QLatin1String PasswordComplexChars("Password::PasswordComplexChars");
static const QLatin1String IsPasswordExpired("Password::IsPasswordExpired");
static const QLatin1String CheckIsPasswordExpired("Password::CheckIsPasswordExpired");
static const QLatin1String CurrentPassword("Password::CurrentPassword");
static const QLatin1String NewPassword("Password::NewPassword");
static const QLatin1String Result("Password::Result");
}

namespace ProvisioningStr {
static const QLatin1String Category("Provisioning");
static const QLatin1String ProvisioningControler("Provisioning::ProvisioningControler");
static const QLatin1String ProvisioningSettings("ProvisioningSettings");
static const QLatin1String SettingsCurrent("Provisioning::Current");
static const QLatin1String SettingsStored("Provisioning::Stored");
static const QLatin1String SettingsRequested("Provisioning::Requested");
static const QLatin1String SettingsQueued("Provisioning::Queued");
static const QLatin1String SettingsEntitySender("Provisioning::EntitySender");
static const QLatin1String SettingsEntitySenderId("Provisioning::EntitySenderId");
static const QLatin1String RemovalEntity("Provisioning::RemovalEntity");
static const QLatin1String DevicePasswordRequired("Provisioning::DevicePasswordRequired");
static const QLatin1String MinDevicePasswordLength("Provisioning::MinDevicePasswordLength");
static const QLatin1String AllowSimpleDevicePassword("Provisioning::AllowSimpleDevicePassword");
static const QLatin1String AlphaNumericDevicePasswordRequired("Provisioning::AlphaNumericDevicePasswordRequired");
static const QLatin1String NumericDevicePasswordRequired("Provisioning::NumericDevicePasswordRequired");
static const QLatin1String MinDevicePasswordComplexCharacters("Provisioning::MinDevicePasswordComplexCharacters");
static const QLatin1String MaxInactivityTimeDeviceLock("Provisioning::MaxInactivityTimeDeviceLock");
static const QLatin1String MaxDevicePasswordFailedAttempts("Provisioning::MaxDevicePasswordFailedAttempts");
static const QLatin1String DevicePasswordExpiration("Provisioning::DevicePasswordExpiration");
static const QLatin1String DevicePasswordHistory("Provisioning::DevicePasswordHistory");
static const QLatin1String DevicePasswordForceChange("Provisioning::DevicePasswordForceChange");
static const QLatin1String MinimalDeviceWipeTypeRequired("Provisioning::MinimalDeviceWipeTypeRequired");
static const QLatin1String AllowRemoteSecurity("Provisioning::AllowRemoteSecurity");
static const QLatin1String SetDevicePassword("Provisioning::SetDevicePassword");
static const QLatin1String ForceAccept("Provisioning::ForceAccept");
static const QLatin1String SenderHeaderLabel("Provisioning::SenderHeaderLabel");
static const QLatin1String TotalEntities("Provisioning::TotalEntities");
namespace SecurityToken {
static const QLatin1String DevicePasswordForceChange("Provisioning::SecurityToken::DevicePasswordForceChange");
static const QLatin1String MinimalDeviceWipeTypeRequired("Provisioning::SecurityToken::MinimalDeviceWipeTypeRequired");
}
namespace Limit {
static const QLatin1String ValueType("Provisioning::Limit::ValueType");
static const QLatin1String AllowedValues("Provisioning::Limit::AllowedValues");
namespace Min {
static const QLatin1String MaxInactivityTimeDeviceLock("Provisioning::Limit::MaxInactivityTimeDeviceLock::Min");
static const QLatin1String MinDevicePasswordLength("Provisioning::Limit::MinDevicePasswordLength::Min");
static const QLatin1String MinDevicePasswordComplexCharacters("Provisioning::Limit::MinDevicePasswordComplexCharacters::Min");
static const QLatin1String MinimalDeviceWipeTypeRequired("Provisioning::Limit::MinimalDeviceWipeTypeRequired::Min");
static const QLatin1String DevicePasswordHistory("Provisioning::Limit::DevicePasswordHistory::Min");
}
namespace Max {
static const QLatin1String MinimalDeviceWipeTypeRequired("Provisioning::Limit::MinimalDeviceWipeTypeRequired::Max");
static const QLatin1String MinDevicePasswordLength("Provisioning::Limit::MinDevicePasswordLength::Max");
}
}
}

namespace ConfigurationsStr {
static const QLatin1String Category("Configurations");
static const QLatin1String ConfigurationControler("Configurations::ConfigurationControler");
static const QLatin1String ConfigurationSettings("Configurations::ConfigurationSettings");
static const QLatin1String TrustedContact("Configurations::TrustedContact");
static const QLatin1String TrustedContactNumber("Configurations::TrustedContactNumber");
static const QLatin1String AutomaticTimeout("Configurations::AutomaticTimeout");
static const QLatin1String EraseDeviceType("Configurations::EraseDeviceType");
static const QLatin1String IsEnabled("Configurations::IsEnabled");
static const QLatin1String WipingState("Configurations::WipingState");
static const QLatin1String LockedState("Configurations::LockedState");
static const QLatin1String AllowedFailedAttempts("Configurations::AllowedFailedAttempts");
static const QLatin1String AllowRemoteSecurity("Configurations::AllowRemoteSecurity");
static const QLatin1String CallStateActive("Configurations::CallStateActive");
static const QLatin1String RequestSettings("Configurations::RequestSettings");
static const QLatin1String DeviceState("Configurations::DeviceState");
static const QLatin1String SenderHeaderLabelList("Configurations::SenderHeaderLabelList");
static const QLatin1String ChainingWin("Configurations::ChainingWin");
}

#endif
