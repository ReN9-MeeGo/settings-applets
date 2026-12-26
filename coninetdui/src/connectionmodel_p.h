#ifndef CONNECTIONMODEL_P_H
#define CONNECTIONMODEL_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "connectionmodel.h"

namespace ConnUi {

class InternetAccessPoint;
class ScanResult;

class ConnectionModelPrivate : public QObject    // sizeof 0x5c
{
    Q_OBJECT

public:
    enum Mode { Mode_0 };    // values unknown

public:
    explicit ConnectionModelPrivate(ConnectionModel &);
    virtual ~ConnectionModelPrivate();

public slots:
    void scanResultUpdated(const ScanResult &result);
    void scanResultExpired(ScanResult result);
    void scanResultExpired(QString id);
    void scanStarted();
    void scanCompleted();
    void scanError();
    void startScan();
    void stopScan();
    void pauseScan();
    void resumeScan();
    void disconnected(const InternetAccessPoint &iap);
    void connecting(const InternetAccessPoint &iap);
    void connected(const InternetAccessPoint &iap);
    void disconnecting(const InternetAccessPoint &iap);
    void internetEnabledChanged(bool enabled);

public:
    void changeConnectionsMode(ConnectionModelPrivate::Mode);    // ?
    void addDefaultConnections();    // ?
    void setIapStatus(const InternetAccessPoint &, ConnectionModel::Status);
    void scanResultExpired(const ScanResult &);    // ?
    void addScanResult(const ScanResult &);    // ?
    void scanResultLessThan(const ScanResult &, const ScanResult &) const;    // ?
    void addRelatedScanResult(const ScanResult &);    // ?
    void scanResultExpired(const QString &);    // ?
    void removeScanResult(const ScanResult &);    // ?

private:
    // members: see notes
};

}

#endif
