#ifndef SERVICEDCONNECTIONHANDLER_H
#define SERVICEDCONNECTIONHANDLER_H

#include <QString>

namespace ConnUi {

class ScanResult;
class ServicedConnectionHandlerPrivate;

class ServicedConnectionHandler    // sizeof 0x4
{

public:
    ServicedConnectionHandler();
    ~ServicedConnectionHandler();

public:
    ScanResult filterScanResult(const ScanResult &) const;
    QString iconName(QString, QString) const;
    QString name(QString, QString) const;

private:
    ServicedConnectionHandlerPrivate *d_ptr;
};

}

#endif
