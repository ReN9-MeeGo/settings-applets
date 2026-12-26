#ifndef CONNECTIONMODEL_H
#define CONNECTIONMODEL_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QAbstractTableModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>
#include <Qt>

namespace ConnUi {

class InternetAccessPoint;
class ScanResult;

class ConnectionModelPrivate;

class ConnectionModel : public QAbstractTableModel    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool scanning READ isScanning)
    Q_ENUMS(Column)
    Q_ENUMS(Status)

public:
    enum Column { TypeColumn = 0, NameColumn = 1, SignalStrengthColumn = 2, ConfigurationColumn = 3, KnownColumn = 4, AutoConnectColumn = 5, StatusColumn = 6, ActiveConnectionColumn = 7, AutoConnectableColumn = 8, ReadOnlyColumn = 9 };
    enum Status { Disconnected = 0, Connecting = 1, Connected = 2, Disconnecting = 3 };

public:
    explicit ConnectionModel(QObject *parent = 0);
    virtual ~ConnectionModel();
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &, int role = Qt::DisplayRole) const;
    virtual QVariant headerData(int, Qt::Orientation, int) const;

signals:
    void scanStarted();
    void scanStopped();
    void scanError();
    void connectionsModeChanged();

public slots:
    void startScan();
    void stopScan();
    void setAllConnectionsMode();
    void setFoundConnectionsMode();
    void setSavedConnectionsMode();
    void clear();
    void removeRow(int idx);

public:
    void unsetActiveConnection(const ScanResult &, bool);    // ?
    void connectionsAt(int) const;    // ?
    void setActiveConnection(const ScanResult &, InternetAccessPoint &);
    bool isScanning() const;
    void filterNewConnection(bool);

private:
    ConnectionModelPrivate *d_ptr;
};

}

#endif
