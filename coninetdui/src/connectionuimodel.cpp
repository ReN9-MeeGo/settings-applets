#include "connectionuimodel.h"
#include "connectionmodel.h"
#include <QStringList>

namespace ConnUi {

static const int COLUMN_COUNT = 8;

/// The items below the root and the two group headers have the group object as internal pointer.
class ConnectionUiModelPrivate
{
public:
    void findFirstManualConnection() const;

    ConnectionUiModel *q_ptr;
    ConnectionModel *model;
    QString knownHeader;
    QString manualHeader;
    QString noConnections;
    QString noKnownConnections;
    mutable int firstManual;
    QObject *root;
    QObject *knownGroup;
    QObject *manualGroup;
};

ConnectionUiModel::ConnectionUiModel(ConnectionModel *model, QObject *parent)
    : QAbstractProxyModel(parent),
      d_ptr(new ConnectionUiModelPrivate)
{
    d_ptr->model = model;
    setSourceModel(model);
    connect(d_ptr->model, SIGNAL(dataChanged(QModelIndex, QModelIndex)),
            this, SLOT(sourceDataChanged(QModelIndex, QModelIndex)));
    connect(d_ptr->model, SIGNAL(rowsInserted(QModelIndex, int, int)),
            this, SLOT(sourceRowsInserted(QModelIndex, int, int)));
    connect(d_ptr->model, SIGNAL(rowsRemoved(QModelIndex, int, int)),
            this, SLOT(sourceRowsRemoved(QModelIndex, int, int)));
    d_ptr->q_ptr = this;
    d_ptr->findFirstManualConnection();

    d_ptr->root = new QObject(this);
    d_ptr->manualGroup = new QObject(d_ptr->root);
    d_ptr->knownGroup = new QObject(d_ptr->root);

    d_ptr->knownHeader = qtTrId("qtn_conn_sic_known_header");
    d_ptr->manualHeader = qtTrId("qtn_conn_manually_used");
    d_ptr->noConnections = qtTrId("qtn_conn_no_known_exists");
    d_ptr->noKnownConnections = qtTrId("qtn_conn_no_known_exists");
}

ConnectionUiModel::~ConnectionUiModel()
{
    delete d_ptr;
    d_ptr = 0;
}

QVariant ConnectionUiModel::data(const QModelIndex &index, int) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    if (!index.isValid() || index.column() != 0) {
        return QVariant();
    }
    if (d->model->rowCount() == 0) {
        return d->noConnections;
    }
    if (index.internalPointer() == d->root) {
        switch (index.row()) {
        case KnownConnectionsGroupHeader:
            return d->knownHeader;
        case UnknownConnectionsGroupHeader:
            return d->manualHeader;
        default:
            return QVariant();
        }
    } else if (index.internalPointer() == d->knownGroup) {
        if (index.row() == 0 && (d->firstManual == 0 || d->model->rowCount() == 0)) {
            return d->noKnownConnections;
        }
    } else if (index.internalPointer() == d->manualGroup) {
        if (index.row() == 0 && d->firstManual == d->model->rowCount()) {
            return d->noKnownConnections;
        }
    }
    QModelIndex sourceIndex = mapToSource(index);
    if (sourceIndex.isValid()) {
        QList<QVariant> values;
        for (int column = 0; column < COLUMN_COUNT; column++) {
            QModelIndex valueIndex = d->model->index(sourceIndex.row(), column);
            values << d->model->data(valueIndex);
        }
        return values;
    }
    return QVariant();
}

void ConnectionUiModel::sourceRowsRemoved(const QModelIndex &, int start, int end)
{
    ConnectionUiModelPrivate *d = d_ptr;
    d->findFirstManualConnection();
    for (int row = start; row <= end; row++) {
        QModelIndex index = mapFromSource(row);
        if (index.row() >= 0) {
            beginRemoveRows(index.parent(), index.row(), index.row());
            endRemoveRows();
        }
    }
}

QModelIndex ConnectionUiModel::mapFromSource(const QModelIndex &sourceIndex) const
{
    return mapFromSource(sourceIndex.row());
}

QModelIndex ConnectionUiModel::mapFromSource(int sourceRow) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    d->findFirstManualConnection();
    if (sourceRow >= d->firstManual) {
        return createIndex(sourceRow - d->firstManual, 0, d->manualGroup);
    } else if (sourceRow >= 0) {
        return createIndex(sourceRow, 0, d->knownGroup);
    }
    return QModelIndex();
}

QModelIndex ConnectionUiModel::mapToSource(const QModelIndex &proxyIndex) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    if (!proxyIndex.isValid()) {
        return QModelIndex();
    }
    void *group = proxyIndex.internalPointer();
    if (group == d->root) {
        return QModelIndex();
    }
    d->findFirstManualConnection();
    int row = -1;
    if (group == d->knownGroup && d->model->rowCount() > 0 && d->firstManual > 0) {
        row = proxyIndex.row();
    } else if (group == d->manualGroup && d->firstManual < d->model->rowCount()) {
        row = proxyIndex.row() + d->firstManual;
    }
    if (row >= 0) {
        return d->model->index(row, 1);
    }
    return QModelIndex();
}

void ConnectionUiModel::sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    ConnectionUiModelPrivate *d = d_ptr;
    d->findFirstManualConnection();
    emit dataChanged(mapFromSource(topLeft), mapFromSource(bottomRight));
}

void ConnectionUiModel::sourceRowsInserted(const QModelIndex &, int start, int end)
{
    ConnectionUiModelPrivate *d = d_ptr;
    int oldFirstManual = d->firstManual;
    d->findFirstManualConnection();
    if (oldFirstManual == 0 && d->firstManual > oldFirstManual) {
        beginRemoveRows(index(0, 0), 0, 0);
        endRemoveRows();
    }
    int inserted = end - start + 1;
    if (d->model->rowCount() - inserted == oldFirstManual
        && d->firstManual < d->model->rowCount()) {
        beginRemoveRows(index(1, 0), 0, 0);
        endRemoveRows();
    }
    for (int row = start; row <= end; row++) {
        QModelIndex index = mapFromSource(d->model->index(row, 0));
        beginInsertRows(index.parent(), index.row(), index.row());
        endInsertRows();
    }
}

void ConnectionUiModelPrivate::findFirstManualConnection() const
{
    if (!model) {
        return;
    }
    firstManual = model->rowCount();
    for (int row = 0; row < model->rowCount(); row++) {
        QModelIndex index = model->index(row, ConnectionModel::AutoConnectColumn);
        if (!model->data(index).toBool()) {
            firstManual = row;
            break;
        }
    }
}

int ConnectionUiModel::columnCount(const QModelIndex &) const
{
    return 1;
}

int ConnectionUiModel::rowCount(const QModelIndex &parent) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    if (d->model->rowCount() == 0) {
        return 1;
    }
    if (!parent.isValid()) {
        return 2;
    }
    if (parent.internalPointer() == d->root) {
        if (parent.row() == 0) {
            return qMax(d->firstManual, 1);
        } else if (parent.row() == 1) {
            return qMax(d->model->rowCount() - d->firstManual, 1);
        }
    }
    return 0;
}

QModelIndex ConnectionUiModel::parent(const QModelIndex &index) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    if (!index.isValid()) {
        return QModelIndex();
    }
    void *group = index.internalPointer();
    if (group == d->root || !group) {
        return QModelIndex();
    }
    if (group == d->knownGroup) {
        return createIndex(0, 0, d->root);
    }
    if (group == d->manualGroup) {
        return createIndex(1, 0, d->root);
    }
    return QModelIndex();
}

QModelIndex ConnectionUiModel::index(int row, int column, const QModelIndex &parent) const
{
    ConnectionUiModelPrivate *d = d_ptr;
    if (column != 0) {
        return QModelIndex();
    }
    if (d->model->rowCount() == 0) {
        return createIndex(row, 0, d->root);
    }
    void *group = parent.internalPointer();
    if (!parent.isValid()) {
        if (row >= 0 && row < 2) {
            return createIndex(row, 0, d->root);
        }
    } else if (group == d->root) {
        if (parent.row() == 0) {
if ((row >= 0 && row < d->firstManual) || row == 0) {
                return createIndex(row, 0, d->knownGroup);
            }
        } else if (parent.row() == 1) {
if ((row >= 0 && row < d->model->rowCount() - d->firstManual) || row == 0) {
                return createIndex(row, 0, d->manualGroup);
            }
        }
    }
    return QModelIndex();
}

}
