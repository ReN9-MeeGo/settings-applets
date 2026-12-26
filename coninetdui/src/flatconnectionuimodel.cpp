#include "flatconnectionuimodel.h"
#include "connectionmodel.h"
#include <QStringList>

namespace ConnUi {

static const int COLUMN_COUNT = 8;

class FlatConnectionUiModelPrivate
{
public:
    FlatConnectionUiModel *q_ptr;
    ConnectionModel *model;
    bool empty;
};

void FlatConnectionUiModel::sourceRowsInserted(const QModelIndex &, int start, int end)
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    if (d->empty) {
        beginRemoveRows(QModelIndex(), 0, 0);
        endRemoveRows();
        d->empty = false;
    }
    for (int row = start; row <= end; row++) {
        QModelIndex index = mapFromSource(d->model->index(row, 0));
        beginInsertRows(index.parent(), index.row(), index.row());
        endInsertRows();
    }
}

void FlatConnectionUiModel::sourceRowsRemoved(const QModelIndex &, int start, int end)
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    for (int row = start; row <= end; row++) {
        QModelIndex index = mapFromSource(d->model->index(row, 0));
        if (index.row() >= 0) {
            beginRemoveRows(index.parent(), index.row(), index.row());
            endRemoveRows();
        }
    }
    bool wasEmpty = d_ptr->empty;
    d_ptr->empty = d_ptr->model->rowCount() <= 0;
    if (!wasEmpty && d_ptr->empty) {
        beginInsertRows(QModelIndex(), 0, 0);
        endInsertRows();
    }
}

QVariant FlatConnectionUiModel::data(const QModelIndex &index, int) const
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    if (!index.isValid() || index.column() != 0 || index.parent().isValid()) {
        return QVariant();
    }
    if (index.row() == 0 && d->empty) {
        return qtTrId("qtn_conn_no_connections");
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

FlatConnectionUiModel::FlatConnectionUiModel(ConnectionModel *model, QObject *parent)
    : QAbstractProxyModel(parent),
      d_ptr(new FlatConnectionUiModelPrivate)
{
    d_ptr->model = model;
    d_ptr->model->filterNewConnection(true);
    d_ptr->empty = d_ptr->model->rowCount() <= 0;
    setSourceModel(d_ptr->model);
    connect(d_ptr->model, SIGNAL(dataChanged(QModelIndex, QModelIndex)),
            this, SLOT(sourceDataChanged(QModelIndex, QModelIndex)));
    connect(d_ptr->model, SIGNAL(rowsInserted(QModelIndex, int, int)),
            this, SLOT(sourceRowsInserted(QModelIndex, int, int)));
    connect(d_ptr->model, SIGNAL(rowsRemoved(QModelIndex, int, int)),
            this, SLOT(sourceRowsRemoved(QModelIndex, int, int)));
    d_ptr->q_ptr = this;
}

FlatConnectionUiModel::~FlatConnectionUiModel()
{
    delete d_ptr;
    d_ptr = 0;
}

void FlatConnectionUiModel::sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    emit dataChanged(mapFromSource(topLeft), mapFromSource(bottomRight));
}

QModelIndex FlatConnectionUiModel::index(int row, int column, const QModelIndex &parent) const
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    if (parent.isValid()) {
        return QModelIndex();
    }
    if (column != 0) {
        return QModelIndex();
    }
    if (row >= d->model->rowCount()) {
        return QModelIndex();
    }
    return createIndex(row, 0);
}

QModelIndex FlatConnectionUiModel::parent(const QModelIndex &) const
{
    return QModelIndex();
}

int FlatConnectionUiModel::rowCount(const QModelIndex &parent) const
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    if (parent.isValid()) {
        return 0;
    }
    if (d->empty) {
        return 1;
    }
    return d->model->rowCount();
}

int FlatConnectionUiModel::columnCount(const QModelIndex &) const
{
    return 1;
}

QModelIndex FlatConnectionUiModel::mapFromSource(const QModelIndex &sourceIndex) const
{
    if (sourceIndex.isValid()) {
        return createIndex(sourceIndex.row(), 0);
    }
    return QModelIndex();
}

QModelIndex FlatConnectionUiModel::mapToSource(const QModelIndex &proxyIndex) const
{
    FlatConnectionUiModelPrivate *d = d_ptr;
    if (!proxyIndex.isValid()) {
        return QModelIndex();
    }
    const bool &empty = d->empty;
    if (!empty) {
        return d->model->index(proxyIndex.row(), 1);
    }
    return QModelIndex();
}

}
