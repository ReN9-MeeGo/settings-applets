#ifndef SERVICEDCONNECTIONHANDLER_H
#define SERVICEDCONNECTIONHANDLER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>

namespace ConnUi {

class ScanResult;

class ServicedConnectionHandler    // sizeof 0x4
{

public:
    ServicedConnectionHandler();
    ~ServicedConnectionHandler();

public:
    void filterScanResult(const ScanResult &) const;    // ?
    void iconName(QString, QString) const;    // ?
    void name(QString, QString) const;    // ?

private:
    // members: see notes
};

class ServicedConnectionHandlerPrivate
{

public:
    void readSettingString(QString, QString) const;    // ?

private:
    // members: see notes
};

}

#endif
