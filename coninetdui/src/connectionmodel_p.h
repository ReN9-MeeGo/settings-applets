#ifndef CONNECTIONMODEL_P_H
#define CONNECTIONMODEL_P_H

#include <radiostate.h>
#include <QHash>
#include <QList>
#include <QMap>
#include <QObject>
#include <QString>
#include <QStringList>
#include "connectionmodel.h"
#include "internetaccesspoint.h"
#include "internetaccesspointfactory.h"
#include "scanresult.h"

namespace ConnUi {

class ConnectionWatcher;
class ScanResultProvider;

class ConnectionModelPrivate : public QObject    // sizeof 0x5c
{
    Q_OBJECT

public:
    enum Mode { AllConnections, FoundConnections, SavedConnections };

public:
    explicit ConnectionModelPrivate(ConnectionModel &);
    virtual ~ConnectionModelPrivate();

public slots:
    void scanResultUpdated(const ScanResult &result);
    void scanResultExpired(const ScanResult &result);
    void scanResultExpired(const QString &id);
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
    void changeConnectionsMode(ConnectionModelPrivate::Mode);
    void addDefaultConnections();
    void setIapStatus(const InternetAccessPoint &, ConnectionModel::Status);
    void addScanResult(const ScanResult &);
    bool scanResultLessThan(const ScanResult &, const ScanResult &) const;
    bool addRelatedScanResult(const ScanResult &);
    void removeScanResult(const ScanResult &);

    QStringList headers;    // 0x8
    QList<ScanResult> results;
    ScanResultProvider *settingsProvider;    // 0x10
    ScanResultProvider *icdProvider;
    ConnectionWatcher *watcher;
    bool scanning;    // 0x1c
    bool scanRequested;
    bool paused;
    InternetAccessPointFactory factory;    // 0x20
    Mode mode;    // 0x2c
    ConnectionModel *q_ptr;
    QHash<ScanResult, int> statuses;    // 0x34
    QMultiMap<ScanResult, ScanResult> relatedResults;    // results of the same service
    bool connectionPending;    // 0x3c
    bool newConnectionFiltered;
    RadioState radioState;    // 0x40
    ScanResult *activeResult;    // 0x4c
    InternetAccessPoint activeAccessPoint;    // 0x50
};

}

#endif
