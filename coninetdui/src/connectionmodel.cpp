#include "connectionmodel.h"
#include "connectionmodel_p.h"
#include "connectionwatcher.h"
#include "icdscanresultprovider.h"
#include "settingsscanresultprovider.h"

namespace ConnUi {

ConnectionModel::~ConnectionModel()
{
    delete d_ptr;
}

void ConnectionModelPrivate::scanResultExpired(const QString &id)
{
    if (mode != SavedConnections) {
        return;
    }
    foreach (ScanResult result, results) {
        if (QString(result.id()) == id) {
            if (result.isSaved() && sender() == icdProvider && results.contains(result)) {
                return;
            }
            removeScanResult(result);
            break;
        }
    }
}

void ConnectionModelPrivate::disconnecting(const InternetAccessPoint &iap)
{
    setIapStatus(iap, ConnectionModel::Disconnecting);
}

void ConnectionModelPrivate::addScanResult(const ScanResult &result)
{
    if (results.contains(result)) {
        return;
    }
    ScanResult filtered = factory.filterScanResult(result);
    if (!filtered.isValid()) {
        return;
    }
    int status = statuses[result];
    if (mode == AllConnections
        || (mode == FoundConnections && filtered.isFound() && status != ConnectionModel::Connected)
        || (mode == SavedConnections && filtered.isSaved())) {
        int row = 0;
        foreach (const ScanResult &other, results) {
            if (scanResultLessThan(filtered, other)) {
                break;
            }
            row++;
        }
        q_ptr->beginInsertRows(QModelIndex(), row, row);
        results.insert(row, filtered);
        q_ptr->endInsertRows();
    }
}

void ConnectionModel::setAllConnectionsMode()
{
    d_ptr->changeConnectionsMode(ConnectionModelPrivate::AllConnections);
}

void ConnectionModel::setFoundConnectionsMode()
{
    d_ptr->changeConnectionsMode(ConnectionModelPrivate::FoundConnections);
}

void ConnectionModel::setSavedConnectionsMode()
{
    d_ptr->changeConnectionsMode(ConnectionModelPrivate::SavedConnections);
}

void ConnectionModelPrivate::changeConnectionsMode(ConnectionModelPrivate::Mode newMode)
{
    if (mode == newMode) {
        return;
    }
    bool sortingChanged = (mode == SavedConnections && newMode != SavedConnections)
        || (mode != SavedConnections && newMode == SavedConnections);
    mode = newMode;
    switch (newMode) {
    case SavedConnections: {
        int row = 0;
        foreach (const ScanResult &result, results) {
            if (!result.isSaved()) {
                q_ptr->removeRow(row);
                row--;
            }
            row++;
        }
    }
    // fall through
    case AllConnections:
        if (settingsProvider) {
            settingsProvider->start();
        }
        break;
    case FoundConnections: {
        if (settingsProvider) {
            settingsProvider->stop();
        }
        int row = 0;
        foreach (const ScanResult &result, results) {
            if (result.isSaved() && !result.isFound()) {
                q_ptr->removeRow(row);
                row--;
            }
            row++;
        }
    }
    }
    if (sortingChanged) {
        foreach (ScanResult result, results) {
            removeScanResult(result);
            addScanResult(result);
        }
    }
    emit q_ptr->connectionsModeChanged();
}

void ConnectionModel::startScan()
{
    if (d_ptr->scanRequested) {
        return;
    }
    d_ptr->scanRequested = true;
    d_ptr->startScan();
}

void ConnectionModelPrivate::startScan()
{
    if (radioState.enabled()) {
        addDefaultConnections();
    }
    if (connectionPending || !radioState.enabled()) {
        pauseScan();
    }
    if ((mode == AllConnections || mode == SavedConnections) && settingsProvider) {
        settingsProvider->start();
    }
    icdProvider->start();
}

QList<ScanResult> ConnectionModel::connectionsAt(int row) const
{
    ScanResult result = d_ptr->results.at(row);
    QList<ScanResult> connections;
    connections.append(result);
    connections += d_ptr->relatedResults.values(result);
    return connections;
}

void ConnectionModelPrivate::disconnected(const InternetAccessPoint &iap)
{
    if (iap.isValid()) {
        setIapStatus(iap, ConnectionModel::Disconnected);
        ScanResult result(iap);
        q_ptr->unsetActiveConnection(result, false);
    }
    connectionPending = false;
    resumeScan();
}

bool ConnectionModelPrivate::scanResultLessThan(const ScanResult &a, const ScanResult &b) const
{
    if (mode == SavedConnections) {
        if (a.isAutoConnect() && !b.isAutoConnect()) {
            return true;
        }
        if (!a.isAutoConnect() && b.isAutoConnect()) {
            return false;
        }
        if (a.priority() > b.priority()) {
            return true;
        }
        if (a.priority() < b.priority()) {
            return false;
        }
        if (!a.isCellular() && b.isCellular()) {
            return a.isAutoConnect();
        }
        if (a.isCellular() && !b.isCellular()) {
            return !a.isAutoConnect();
        }
        return QString::localeAwareCompare(a.name(), b.name()) < 0;
    }
    int statusA = statuses.value(a);
    int statusB = statuses.value(b);
    if (statusA == ConnectionModel::Connected && statusB != ConnectionModel::Connected) {
        return true;
    }
    if (statusA != ConnectionModel::Connected && statusB == ConnectionModel::Connected) {
        return false;
    }
    return a < b;
}

void ConnectionModel::setActiveConnection(const ScanResult &result, InternetAccessPoint &accessPoint)
{
    if (!d_ptr->results.contains(result)) {
        return;
    }
    delete d_ptr->activeResult;
    d_ptr->activeResult = new ScanResult(d_ptr->results.at(d_ptr->results.indexOf(result)));
    d_ptr->activeAccessPoint = accessPoint;
}

void ConnectionModelPrivate::connected(const InternetAccessPoint &iap)
{
    ScanResult result(iap);
    q_ptr->unsetActiveConnection(result, true);
    setIapStatus(iap, ConnectionModel::Connected);
    connectionPending = false;
    resumeScan();
}

void ConnectionModelPrivate::internetEnabledChanged(bool enabled)
{
    if (!enabled) {
        pauseScan();
    } else {
        resumeScan();
    }
}

void ConnectionModelPrivate::resumeScan()
{
    if (!paused) {
        return;
    }
    if (connectionPending) {
        return;
    }
    if (!radioState.enabled()) {
        return;
    }
    addDefaultConnections();
    if (settingsProvider) {
        settingsProvider->resume();
    }
    icdProvider->resume();
    paused = false;
}

void ConnectionModelPrivate::addDefaultConnections()
{
    QList<InternetAccessPoint> connections = factory.defaultConnections();
    foreach (InternetAccessPoint connection, connections) {
        if (connection.isValid() && (!newConnectionFiltered || !connection.type().endsWith("NEW"))) {
            addScanResult(ScanResult(connection));
        }
    }
}

void ConnectionModelPrivate::scanResultUpdated(const ScanResult &result)
{
    if (!result.serviceType().isEmpty()) {
        if (addRelatedScanResult(result)) {
            return;
        }
    }
    if (results.contains(result)) {
        ScanResult updated = results[results.indexOf(result)];
        removeScanResult(result);
        updated.updateFromScanResult(result);
        addScanResult(updated);
    } else {
        addScanResult(result);
    }
}

QVariant ConnectionModel::data(const QModelIndex &index, int role) const
{
    int row = index.row();
    int column = index.column();
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    if (row >= d_ptr->results.size()) {
        return QVariant();
    }
    if (column < 0 || column >= d_ptr->headers.size()) {
        return QVariant();
    }
    const ScanResult &result = d_ptr->results[row];
    InternetAccessPointFactory factory;
    switch (column) {
    case TypeColumn:
        return result.networkType();
    case NameColumn:
        return result.name();
    case SignalStrengthColumn:
        return result.signalStrength();
    case ConfigurationColumn: {
        QList<QVariant> configurations;
        QList<ScanResult> connections = connectionsAt(row);
        foreach (const ScanResult &connection, connections) {
            configurations.append(QVariant(connection.configuration()));
        }
        return configurations;
    }
    case KnownColumn:
        return result.isSaved();
    case AutoConnectColumn:
        return result.isAutoConnect();
    case StatusColumn:
        return d_ptr->statuses.value(result);
    case ActiveConnectionColumn:
        return d_ptr->activeResult && result == *d_ptr->activeResult && d_ptr->connectionPending;
    case AutoConnectableColumn:
        return factory.isAutoconnectable(result);
    case ReadOnlyColumn: {
        if (!result.isSaved()) {
            return false;
        }
        InternetAccessPoint accessPoint = factory.create(result);
        return accessPoint.property("readonly");
    }
    }
    return QVariant();
}

void ConnectionModelPrivate::setIapStatus(const InternetAccessPoint &iap, ConnectionModel::Status status)
{
    if (!iap.isValid()) {
        return;
    }
    ScanResult result(iap);
    if (status != ConnectionModel::Disconnected) {
        result.setFound(true);
    }
    statuses[result] = status;
    scanResultUpdated(result);
}

bool ConnectionModelPrivate::addRelatedScanResult(const ScanResult &result)
{
    foreach (ScanResult known, results) {
        if (known.serviceType() == result.serviceType() && known.serviceId() == result.serviceId()
            && !(known == result)) {
            QList<ScanResult> related = relatedResults.values(known);
            if (related.contains(result)) {
                relatedResults.remove(known, result);
            }
            relatedResults.insert(known, result);
            return true;
        }
    }
    return false;
}

void ConnectionModel::unsetActiveConnection(const ScanResult &result, bool remove)
{
    if (d_ptr->activeResult
        && (*d_ptr->activeResult == result || d_ptr->activeAccessPoint.id() == result.id())) {
        if (remove) {
            d_ptr->removeScanResult(*d_ptr->activeResult);
        }
        delete d_ptr->activeResult;
        d_ptr->activeResult = 0;
        d_ptr->activeAccessPoint = InternetAccessPoint();
    }
}

ConnectionModelPrivate::ConnectionModelPrivate(ConnectionModel &model)
    : QObject(0),
      settingsProvider(0),
      icdProvider(0),
      watcher(0),
      scanning(false),
      scanRequested(false),
      paused(false),
      mode(AllConnections),
      q_ptr(&model),
      connectionPending(false),
      newConnectionFiltered(true),
      radioState(RadioState::WLAN),
      activeResult(0)
{
    headers.append("Connection:Type");
    headers.append("Connection:Name");
    headers.append("Connection:Signal");
    headers.append("Connection:Configuration");
    headers.append("Connection:Known");
    headers.append("Connection:AutoConnect");
    headers.append("Connection:Status");
    headers.append("Connection:ActiveConnection");
    headers.append("Connection:AutoConnectable");
    headers.append("Connection:ReadOnly");

    QList<ScanResultProvider *> providers;
    settingsProvider = new SettingsScanResultProvider(this);
    providers.append(settingsProvider);
    icdProvider = new IcdScanResultProvider(this);
    providers.append(icdProvider);
    foreach (ScanResultProvider *provider, providers) {
        connect(provider, SIGNAL(started()), this, SLOT(scanStarted()));
        connect(provider, SIGNAL(completed()), this, SLOT(scanCompleted()));
        connect(provider, SIGNAL(error()), this, SLOT(scanError()));
        connect(provider, SIGNAL(resultUpdated(ScanResult)), this, SLOT(scanResultUpdated(ScanResult)));
        connect(provider, SIGNAL(resultExpired(ScanResult)), this, SLOT(scanResultExpired(ScanResult)));
        connect(provider, SIGNAL(resultExpired(QString)), this, SLOT(scanResultExpired(QString)));
    }

    watcher = new ConnectionWatcher(this);
    connect(watcher, SIGNAL(disconnected(InternetAccessPoint)), this, SLOT(disconnected(InternetAccessPoint)));
    connect(watcher, SIGNAL(connecting(InternetAccessPoint)), this, SLOT(connecting(InternetAccessPoint)));
    connect(watcher, SIGNAL(connected(InternetAccessPoint)), this, SLOT(connected(InternetAccessPoint)));
    connect(watcher, SIGNAL(disconnecting(InternetAccessPoint)), this, SLOT(disconnecting(InternetAccessPoint)));
    connect(&radioState, SIGNAL(enabledChanged(bool)), this, SLOT(internetEnabledChanged(bool)));
}

void ConnectionModelPrivate::connecting(const InternetAccessPoint &iap)
{
    setIapStatus(iap, ConnectionModel::Connecting);
    connectionPending = true;
    pauseScan();
    if (iap == activeAccessPoint && activeResult) {
        removeScanResult(*activeResult);
        addScanResult(*activeResult);
    }
}

void ConnectionModelPrivate::scanResultExpired(const ScanResult &result)
{
    int row = results.indexOf(result);
    if (row >= 0) {
        ScanResult expired = results[row];
        expired.expire();
        removeScanResult(result);
        addScanResult(expired);
    }
    if (mode == SavedConnections) {
        if (result.isSaved() && sender() == icdProvider && results.contains(result)) {
            return;
        }
        removeScanResult(result);
    }
}

ConnectionModel::ConnectionModel(QObject *parent)
    : QAbstractTableModel(parent),
      d_ptr(new ConnectionModelPrivate(*this))
{
}

void ConnectionModelPrivate::removeScanResult(const ScanResult &result)
{
    int row = results.indexOf(result);
    if (row >= 0) {
        q_ptr->removeRow(row);
    }
}

ConnectionModelPrivate::~ConnectionModelPrivate()
{
}

void ConnectionModel::removeRow(int idx)
{
    beginRemoveRows(QModelIndex(), idx, idx);
    d_ptr->results.removeAt(idx);
    endRemoveRows();
}

QVariant ConnectionModel::headerData(int section, Qt::Orientation, int role) const
{
    if (role == Qt::DisplayRole) {
        if (section >= 0 && section < d_ptr->headers.size()) {
            return d_ptr->headers.at(section);
        }
    }
    return QVariant();
}

void ConnectionModelPrivate::scanStarted()
{
    if (qobject_cast<ScanResultProvider *>(sender()) != icdProvider) {
        return;
    }
    if (scanning) {
        return;
    }
    if (!scanRequested) {
        return;
    }
    scanning = true;
    emit q_ptr->scanStarted();
}

void ConnectionModel::clear()
{
    if (!d_ptr->results.isEmpty()) {
        beginRemoveRows(QModelIndex(), 0, d_ptr->results.size() - 1);
        d_ptr->results.clear();
        endRemoveRows();
    }
    if (d_ptr->activeResult) {
        delete d_ptr->activeResult;
        d_ptr->activeResult = 0;
    }
    d_ptr->activeAccessPoint = InternetAccessPoint();
}

void ConnectionModelPrivate::scanError()
{
    scanning = false;
    emit q_ptr->scanError();
    scanCompleted();
}

void ConnectionModelPrivate::scanCompleted()
{
    if (qobject_cast<ScanResultProvider *>(sender()) != icdProvider) {
        return;
    }
    if (!scanning) {
        return;
    }
    scanning = false;
    emit q_ptr->scanStopped();
}

void ConnectionModel::stopScan()
{
    d_ptr->stopScan();
    d_ptr->scanRequested = false;
}

void ConnectionModelPrivate::stopScan()
{
    if (settingsProvider) {
        settingsProvider->stop();
    }
    icdProvider->stop();
}

void ConnectionModelPrivate::pauseScan()
{
    if (paused) {
        return;
    }
    paused = true;
    if (settingsProvider) {
        settingsProvider->pause();
    }
    icdProvider->pause();
}

int ConnectionModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return d_ptr->results.size();
}

int ConnectionModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return d_ptr->headers.size();
}

void ConnectionModel::filterNewConnection(bool filter)
{
    d_ptr->newConnectionFiltered = filter;
}

bool ConnectionModel::isScanning() const
{
    return d_ptr->scanning;
}

}
