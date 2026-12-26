#include "bluetoothdeviceinfoutils.h"

namespace ConnUi {

enum {
    MajorMask = 0x1f00,
    DeviceMask = 0x1ffc
};

static const struct {
    const char *uuid;
    const char *name;
} profiles[] = {
    { "00001101-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_spp" },
    { "00001103-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_dun" },
    { "00001105-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_opp" },
    { "00001106-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_ftp" },
    { "00001108-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_hsp" },
    { "0000110b-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_a2dp" },
    { "0000111e-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_hfp" },
    { "0000112d-0000-1000-8000-00805f9b34fb", "qtn_conn_bt_sap" },
    { "0x1101", "qtn_conn_bt_spp" },
    { "0x1103", "qtn_conn_bt_dun" },
    { "0x1105", "qtn_conn_bt_opp" },
    { "0x1106", "qtn_conn_bt_ftp" },
    { "0x1108", "qtn_conn_bt_hsp" },
    { "0x110B", "qtn_conn_bt_a2dp" },
    { "0x111E", "qtn_conn_bt_hfp" },
    { "0x112D", "qtn_conn_bt_sap" },
    { "0x112E", "qtn_conn_bt_bpap" },
};

// The major class only is meant when minor is null.
static const struct {
    const char *major;
    const char *minor;
    unsigned int classOfDevice;
} deviceClasses[] = {
    { 0, 0, 0x1ffc },
    { "miscellaneous", 0, 0xfc },
    { "computer", 0, 0x1fc },
    { "computer", "uncategorized", 0x100 },
    { "computer", "desktop", 0x104 },
    { "computer", "server", 0x108 },
    { "computer", "laptop", 0x10c },
    { "computer", "handheld", 0x110 },
    { "computer", "palm", 0x114 },
    { "computer", "wearable", 0x118 },
    { "phone", 0, 0x2fc },
    { "phone", "uncategorized", 0x200 },
    { "phone", "cellular", 0x204 },
    { "phone", "cordless", 0x208 },
    { "phone", "smart phone", 0x20c },
    { "phone", "modem", 0x210 },
    { "phone", "isdn", 0x214 },
    { "access point", 0, 0x3fc },
    { "audio/video", 0, 0x4fc },
    { "audio/video", "uncategorized", 0x400 },
    { "audio/video", "headset", 0x404 },
    { "audio/video", "handsfree", 0x408 },
    { "peripheral", 0, 0x500 },
    { "peripheral", "uncategorized", 0x500 },
    { "peripheral", "keyboard", 0x540 },
    { "peripheral", "pointing", 0x580 },
    { "peripheral", "combo", 0x5c0 },
    { "imaging", 0, 0x6f0 },
    { "imaging", "display", 0x610 },
    { "imaging", "camera", 0x620 },
    { "imaging", "scanner", 0x640 },
    { "imaging", "printer", 0x680 },
    { "wearable", 0, 0x7fc },
    { "toy", 0, 0x8fc },
    { "uncategorized", 0, 0x1ffc },
    { 0, 0, 0 },
};

QString BluetoothDeviceInfoUtils::codIconId(unsigned int classOfDevice)
{
    QString major;
    QString minor;
    QString iconId = "icon-m-bluetooth-devices";
    if (parseClassOfDevice(classOfDevice, major, minor, false)) {
        if (major == "phone") {
            iconId = "icon-m-common-phone";
        } else if (major == "access point") {
            // Not an icon: the class name is returned.
            iconId = "access point";
        } else if (major == "audio/video") {
            if (minor == "headset") {
                iconId = "icon-m-common-handsfree";
            } else if (minor == "handsfree") {
                iconId = "icon-m-bluetooth-carkit";
            } else {
                iconId = "icon-m-bluetooth-video-audio";
            }
        } else if (major == "computer") {
            if (minor == "laptop") {
                iconId = "icon-m-bluetooth-laptop";
            } else if (minor == "handheld") {
                iconId = "icon-m-bluetooth-pda";
            }
        } else if (major == "peripheral") {
            if (minor == "keyboard") {
                iconId = "icon-m-common-keyboard";
            }
        } else if (major == "imaging") {
            if (minor == "camera") {
                iconId = "icon-m-common-camera";
            } else if (minor == "printer") {
                iconId = "icon-m-common-printer";
            }
        }
    }
    return iconId;
}

BluetoothDevice::MajorClass BluetoothDeviceInfoUtils::stringToMajorClass(const QString &name)
{
    if (name == "miscellaneous") {
        return BluetoothDevice::Miscellaneous;
    }
    if (name == "computer") {
        return BluetoothDevice::Computer;
    }
    if (name == "phone") {
        return BluetoothDevice::Phone;
    }
    if (name == "access point") {
        return BluetoothDevice::LANAccessPoint;
    }
    if (name == "audio/video") {
        return BluetoothDevice::AudioVideo;
    }
    if (name == "peripheral") {
        return BluetoothDevice::Peripheral;
    }
    if (name == "imaging") {
        return BluetoothDevice::Imaging;
    }
    if (name == "wearable") {
        return BluetoothDevice::Wearable;
    }
    if (name == "toy") {
        return BluetoothDevice::Toy;
    }
    return BluetoothDevice::Uncategorized;
}

BluetoothDeviceInfoUtils::BondingMode BluetoothDeviceInfoUtils::stringToBondingMode(const QString &mode)
{
    if (mode == "require") {
        return RequireBonding;
    }
    if (mode.startsWith("require=")) {
        return SpecialBonding;
    }
    if (mode == "force") {
        return ForceBonding;
    }
    return NoBonding;
}

QMap<QString, BluetoothDevice::ServiceClass> BluetoothDeviceInfoUtils::serviceClassMap()
{
    QMap<QString, BluetoothDevice::ServiceClass> map;
    map.insert("positioning", BluetoothDevice::Positioning);
    map.insert("networking", BluetoothDevice::Networking);
    map.insert("rendering", BluetoothDevice::Rendering);
    map.insert("capturing", BluetoothDevice::Capturing);
    map.insert("object transfer", BluetoothDevice::ObjectTransfer);
    map.insert("audio", BluetoothDevice::Audio);
    map.insert("telephony", BluetoothDevice::Telephony);
    map.insert("information", BluetoothDevice::Information);
    map.insert("", BluetoothDevice::AllServiceClasses);
    return map;
}

bool BluetoothDeviceInfoUtils::classOfDeviceStrToInt(unsigned int &classOfDevice, QString major, QString minor)
{
    for (int i = 0; deviceClasses[i].classOfDevice || deviceClasses[i].major || deviceClasses[i].minor; ++i) {
        if (major == deviceClasses[i].major && minor == deviceClasses[i].minor) {
            classOfDevice = deviceClasses[i].classOfDevice;
            return true;
        }
    }
    return false;
}

bool BluetoothDeviceInfoUtils::parseMajorCoD(unsigned int classOfDevice, QString &major)
{
    QString minor = "ignore";
    return parseClassOfDevice(classOfDevice, major, minor, true);
}

bool BluetoothDeviceInfoUtils::parseClassOfDevice(unsigned int classOfDevice, QString &major, QString &minor, bool majorOnly)
{
    bool found = false;
    for (int i = 0; deviceClasses[i].classOfDevice || deviceClasses[i].major || deviceClasses[i].minor; ++i) {
        if (deviceClasses[i].classOfDevice == (classOfDevice & DeviceMask) && deviceClasses[i].minor && !majorOnly) {
            major = deviceClasses[i].major;
            minor = deviceClasses[i].minor;
            return true;
        }
        if (!((classOfDevice ^ deviceClasses[i].classOfDevice) & MajorMask)) {
            if (!deviceClasses[i].minor && majorOnly) {
                major = deviceClasses[i].major;
                return true;
            }
            if (!majorOnly) {
                major = deviceClasses[i].major;
                minor = "null";
                found = true;
            }
        }
    }
    return found;
}

// Positioning is added twice.
QStringList BluetoothDeviceInfoUtils::serviceClassesToList(const QFlags<BluetoothDevice::ServiceClass> &classes)
{
    QStringList names;
    if (classes & BluetoothDevice::Positioning) {
        names.append("positioning");
    }
    if (classes & BluetoothDevice::Networking) {
        names.append("networking");
    }
    if (classes & BluetoothDevice::Rendering) {
        names.append("rendering");
    }
    if (classes & BluetoothDevice::Capturing) {
        names.append("capturing");
    }
    if (classes & BluetoothDevice::ObjectTransfer) {
        names.append("object transfer");
    }
    if (classes & BluetoothDevice::Positioning) {
        names.append("positioning");
    }
    if (classes & BluetoothDevice::Audio) {
        names.append("audio");
    }
    if (classes & BluetoothDevice::Telephony) {
        names.append("telephony");
    }
    if (classes & BluetoothDevice::Information) {
        names.append("information");
    }
    return names;
}

QString BluetoothDeviceInfoUtils::bluetoothAddressFromString(const QString &mode)
{
    if (mode.indexOf("=") <= 0) {
        return QString();
    }
    return mode.section("=", 1);
}

QStringList BluetoothDeviceInfoUtils::uuidsToProfileNames(const QStringList &uuids)
{
    QStringList names;
    foreach (QString uuid, uuids) {
        for (unsigned int i = 0; i < sizeof(profiles) / sizeof(profiles[0]); ++i) {
            if (uuid.compare(profiles[i].uuid, Qt::CaseInsensitive) == 0) {
                names.append(profiles[i].name);
                break;
            }
        }
    }
    return names;
}

QString BluetoothDeviceInfoUtils::majorClassToString(const BluetoothDevice::MajorClass &majorClass)
{
    switch (majorClass) {
    case BluetoothDevice::Miscellaneous:
        return "miscellaneous";
    case BluetoothDevice::Computer:
        return "computer";
    case BluetoothDevice::Phone:
        return "phone";
    case BluetoothDevice::LANAccessPoint:
        return "access point";
    case BluetoothDevice::AudioVideo:
        return "audio/video";
    case BluetoothDevice::Peripheral:
        return "peripheral";
    case BluetoothDevice::Imaging:
        return "imaging";
    case BluetoothDevice::Wearable:
        return "wearable";
    case BluetoothDevice::Toy:
        return "toy";
    default:
        return "uncategorized";
    }
}

bool BluetoothDeviceInfoUtils::compareCoD(unsigned int first, unsigned int second, bool majorOnly)
{
    if (majorOnly) {
        return (first & MajorMask) == (second & MajorMask);
    }
    return (first & DeviceMask) == (second & DeviceMask);
}

}
