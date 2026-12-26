#ifndef BLUETOOTHDEVICEINFOUTILS_H
#define BLUETOOTHDEVICEINFOUTILS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QFlags>
#include <QString>
#include <QStringList>
#include "bluetoothdevice.h"

namespace ConnUi {

class BluetoothDeviceInfoUtils
{

public:
    void codIconId(unsigned int);    // ?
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
