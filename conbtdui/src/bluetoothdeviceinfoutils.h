#ifndef BLUETOOTHDEVICEINFOUTILS_H
#define BLUETOOTHDEVICEINFOUTILS_H

#include <QFlags>
#include <QString>
#include <QStringList>
#include "bluetoothdevice.h"

namespace ConnUi {

class BluetoothDeviceInfoUtils
{

public:
    static QString codIconId(unsigned int classOfDevice);
    void stringToMajorClass(const QString &);    // ?
    void stringToBondingMode(const QString &);    // ?
    void serviceClassMap();    // ?
    void classOfDeviceStrToInt(unsigned int &, QString, QString);    // ?
    void parseMajorCoD(unsigned int, QString &);    // ?
    void parseClassOfDevice(unsigned int, QString &, QString &, bool);    // ?
    void serviceClassesToList(QFlags<BluetoothDevice::ServiceClass> const &);    // ?
    void bluetoothAddressFromString(const QString &);    // ?
    static QStringList uuidsToProfileNames(const QStringList &uuids);
    void majorClassToString(const BluetoothDevice::MajorClass &);    // ?
    void compareCoD(unsigned int, unsigned int, bool);    // ?

private:
    // members: see notes
};

}

#endif
