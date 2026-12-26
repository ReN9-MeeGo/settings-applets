#ifndef BLUETOOTHDEVICEINFOUTILS_H
#define BLUETOOTHDEVICEINFOUTILS_H

#include <QFlags>
#include <QMap>
#include <QString>
#include <QStringList>
#include "bluetoothdevice.h"

namespace ConnUi {

class BluetoothDeviceInfoUtils
{

public:
    enum BondingMode { NoBonding = 0, RequireBonding = 1, SpecialBonding = 2, ForceBonding = 3 };

    static QString codIconId(unsigned int classOfDevice);
    static BluetoothDevice::MajorClass stringToMajorClass(const QString &name);
    static BondingMode stringToBondingMode(const QString &mode);
    static QMap<QString, BluetoothDevice::ServiceClass> serviceClassMap();
    static bool classOfDeviceStrToInt(unsigned int &classOfDevice, QString major, QString minor);
    static bool parseMajorCoD(unsigned int classOfDevice, QString &major);
    static bool parseClassOfDevice(unsigned int classOfDevice, QString &major, QString &minor, bool majorOnly);
    static QStringList serviceClassesToList(const QFlags<BluetoothDevice::ServiceClass> &classes);
    static QString bluetoothAddressFromString(const QString &mode);
    static QStringList uuidsToProfileNames(const QStringList &uuids);
    static QString majorClassToString(const BluetoothDevice::MajorClass &majorClass);
    static bool compareCoD(unsigned int first, unsigned int second, bool majorOnly);
};

}

#endif
