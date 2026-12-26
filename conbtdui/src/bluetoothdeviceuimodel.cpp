#include "bluetoothdeviceuimodel.h"
#include "bluetoothadapter.h"
#include "bluetoothdevicemodel.h"
#include <MLocale>

namespace ConnUi {

// NONMATCHING: block order (bisim equal)
QVariant BluetoothDeviceUiModel::data(const QModelIndex &proxyIndex, int role) const
{
    Q_D(const BluetoothDeviceUiModel);
    Q_UNUSED(role);
    int row = proxyIndex.row();
    if (!proxyIndex.isValid() || proxyIndex.column() != 0) {
        return QVariant();
    }
    if (proxyIndex.internalPointer() == d->rootGroup) {
        if (row == d->otherGroupRow()) {
            if (d_ptr->isPairedDevicesGroupVisible()) {
                return qtTrId("qtn_conn_bt_other_devices");
            } else {
                return qtTrId("qtn_conn_bt_devices_in_range");
            }
        } else if (row == 0) {
            return qtTrId("qtn_conn_bt_paired_devices");
        } else if (row == d->blockedGroupRow()) {
            return qtTrId("qtn_conn_bt_blocked_devices");
        }
        return QVariant();
    } else if (proxyIndex.internalPointer() == d->pairedGroup) {
        // always a device
    } else if (proxyIndex.internalPointer() == d->otherGroup) {
        if (row == 0) {
            if (d->firstNotPairedDevice < 0) {
                if (!d_ptr->scanFinished) {
                    return QString();
                }
                if (d_ptr->sourceModel->adapter() && !d_ptr->sourceModel->adapter()->isPowered()) {
                    return qtTrId("qtn_conn_bt_is_off");
                } else {
                    return qtTrId("qtn_conn_no_devices_found");
                }
            }
        }
    }
    QModelIndex sourceIndex = mapToSource(proxyIndex);
    if (!sourceIndex.isValid()) {
        return QVariant();
    }
    QVariantList values;
    for (int i = 0; i < BluetoothDeviceModel::ColumnCount; i++) {
        QModelIndex index = d->sourceModel->index(sourceIndex.row(), i);
        values << d->sourceModel->data(index);
    }
    return values;
}

BluetoothDeviceUiModel::BluetoothDeviceUiModel(BluetoothDeviceModel *model, QObject *parent)
    : QAbstractProxyModel(parent),
      d_ptr(new BluetoothDeviceUiModelPrivate)
{
    d_ptr->sourceModel = model;
    setSourceModel(model);
    connect(d_ptr->sourceModel, SIGNAL(dataChanged(QModelIndex, QModelIndex)),
            this, SLOT(sourceDataChanged(QModelIndex, QModelIndex)));
    connect(d_ptr->sourceModel, SIGNAL(rowsInserted(QModelIndex, int, int)),
            this, SLOT(sourceRowsInserted(QModelIndex, int, int)));
    connect(d_ptr->sourceModel, SIGNAL(rowsRemoved(QModelIndex, int, int)),
            this, SLOT(sourceRowsRemoved(QModelIndex, int, int)));
    if (d_ptr->sourceModel->adapter()) {
        d_ptr->scanFinished = !d_ptr->sourceModel->adapter()->isPowered();
    } else {
        d_ptr->scanFinished = true;
    }
    d_ptr->model = this;
    d_ptr->findFirstNotPairedDevice();
    d_ptr->rootGroup = new QObject(this);
    d_ptr->otherGroup = new QObject(d_ptr->rootGroup);
    d_ptr->pairedGroup = new QObject(d_ptr->rootGroup);
    d_ptr->blockedGroup = new QObject(d_ptr->rootGroup);
    d_ptr->blockedDevicesHidden = false;
}

// true only when the first is false and the second true
static inline bool becomesTrue(const bool &before, const bool &after)
{
    return !before && after;
}

void BluetoothDeviceUiModel::sourceRowsInserted(const QModelIndex &parent, int start, int end)
{
    Q_D(BluetoothDeviceUiModel);
    Q_UNUSED(parent);
    bool pairedVisible = d->pairedDevicesVisible;
    int firstBlocked = d->firstBlockedDevice;
    int firstNotPaired = d->firstNotPairedDevice;
    d->findFirstNotPairedDevice();
    if (becomesTrue(pairedVisible, d->pairedDevicesVisible)) {
        beginInsertRows(QModelIndex(), 0, 0);
        endInsertRows();
    }
    if (firstBlocked < 0 && d->firstBlockedDevice >= 0) {
        int row = d->blockedGroupRow();
        beginInsertRows(QModelIndex(), row, row);
        endInsertRows();
    }
    if (firstNotPaired < 0 && d->firstNotPairedDevice >= 0) {
        beginRemoveRows(index(d->otherGroupRow(), 0), 0, 0);
        endRemoveRows();
    }
    for (int i = start; i <= end; i++) {
        QModelIndex index = mapFromSource(i);
        int row = index.row();
        beginInsertRows(index.parent(), row, row);
        endInsertRows();
    }
}

void BluetoothDeviceUiModel::sourceRowsRemoved(const QModelIndex &parent, int start, int end)
{
    Q_D(BluetoothDeviceUiModel);
    Q_UNUSED(parent);
    bool pairedVisible = d->pairedDevicesVisible;
    int firstBlocked = d->firstBlockedDevice;
    int firstNotPaired = d->firstNotPairedDevice;
    d->findFirstNotPairedDevice();
    for (int i = start; i <= end; i++) {
        QModelIndex index = mapFromSource(i);
        if (index.row() >= 0) {
            QModelIndex group;
            if (i < firstNotPaired || firstNotPaired == 0) {
                group = createIndex(0, 0, d->rootGroup);
            } else if (i < firstBlocked) {
                group = createIndex(1, 0, d->rootGroup);
            } else if (firstNotPaired < 0) {
                group = createIndex(1, 0, d->rootGroup);
            } else {
                group = createIndex(2, 0, d->rootGroup);
            }
            beginRemoveRows(group, index.row(), index.row());
            endRemoveRows();
        }
    }
    if (pairedVisible && !d->pairedDevicesVisible) {
        beginRemoveRows(QModelIndex(), 0, 0);
        endRemoveRows();
    }
    if (firstBlocked >= 0 && d->firstBlockedDevice < 0) {
        int row = d->blockedGroupRow();
        beginRemoveRows(QModelIndex(), row, row);
        endRemoveRows();
    }
    if ((d->firstNotPairedDevice < 0) & (firstNotPaired >= 0)) {
        beginInsertRows(createIndex(d->otherGroupRow(), 0), 0, 0);
        endInsertRows();
    }
}

QModelIndex BluetoothDeviceUiModel::mapFromSource(int sourceRow) const
{
    Q_D(const BluetoothDeviceUiModel);
    d->findFirstNotPairedDevice();
    if (d->firstBlockedDevice >= 0 && sourceRow >= d->firstBlockedDevice) {
        return createIndex(sourceRow - d->firstBlockedDevice, 0, d->blockedGroup);
    }
    if (d->firstNotPairedDevice >= 0 && sourceRow >= d->firstNotPairedDevice) {
        return createIndex(sourceRow - d->firstNotPairedDevice, 0, d->otherGroup);
    }
    if (sourceRow >= 0) {
        return createIndex(sourceRow, 0, d->pairedGroup);
    }
    return QModelIndex();
}

QModelIndex BluetoothDeviceUiModel::mapFromSource(const QModelIndex &sourceIndex) const
{
    return mapFromSource(sourceIndex.row());
}

QModelIndex BluetoothDeviceUiModel::mapToSource(const QModelIndex &proxyIndex) const
{
    Q_D(const BluetoothDeviceUiModel);
    if (!proxyIndex.isValid()) {
        return QModelIndex();
    }
    void *group = proxyIndex.internalPointer();
    if (group == d->rootGroup) {
        return QModelIndex();
    }
    d->findFirstNotPairedDevice();
    int row = -1;
    if (group == d->blockedGroup && d->firstBlockedDevice >= 0) {
        row = d->firstBlockedDevice + proxyIndex.row();
    } else if (group == d->otherGroup && d->firstNotPairedDevice >= 0) {
        row = d->firstNotPairedDevice + proxyIndex.row();
    } else if (group == d->pairedGroup && d->sourceModel->rowCount() > 0) {
        row = proxyIndex.row();
    }
    if (row >= 0) {
        return d->sourceModel->index(row, BluetoothDeviceModel::NameColumn);
    }
    return QModelIndex();
}

void BluetoothDeviceUiModelPrivate::findFirstNotPairedDevice() const
{
    firstNotPairedDevice = -1;
    findFirstBlockedDevice();
    pairedDevicesVisible = false;
    if (sourceModel) {
        int count = sourceModel->rowCount();
        if (firstBlockedDevice >= 0) {
            count = firstBlockedDevice;
        }
        for (int i = 0; i < count; i++) {
            QModelIndex index = sourceModel->index(i, BluetoothDeviceModel::PairedColumn);
            if (!sourceModel->data(index).toBool()) {
                firstNotPairedDevice = i;
                break;
            }
            pairedDevicesVisible = true;
        }
    }
}

void BluetoothDeviceUiModelPrivate::findFirstBlockedDevice() const
{
    firstBlockedDevice = -1;
    if (sourceModel) {
        for (int i = 0; i < sourceModel->rowCount(); i++) {
            QModelIndex index = sourceModel->index(i, BluetoothDeviceModel::BlockedColumn);
            if (sourceModel->data(index).toBool()) {
                firstBlockedDevice = i;
                break;
            }
        }
    }
}

void BluetoothDeviceUiModel::sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    Q_D(BluetoothDeviceUiModel);
    d->findFirstNotPairedDevice();
    emit dataChanged(mapFromSource(topLeft), mapFromSource(bottomRight));
}

BluetoothDeviceUiModel::~BluetoothDeviceUiModel()
{
    delete d_ptr;
    d_ptr = 0;
}

bool BluetoothDeviceUiModelPrivate::isPairedDevicesGroupVisible() const
{
    return pairedDevicesVisible;
}

QModelIndex BluetoothDeviceUiModel::index(int row, int column, const QModelIndex &parent) const
{
    Q_D(const BluetoothDeviceUiModel);
    if (column != 0 || row < 0) {
        return QModelIndex();
    }
    if (!parent.isValid()) {
        if (row == d->otherGroupRow()
            || (d->isPairedDevicesGroupVisible() && row == 0)
            || (d->isBlockedDevicesGroupVisible() && row == d->blockedGroupRow())) {
            return createIndex(row, column, d->rootGroup);
        }
    }
    if (parent.row() == d->otherGroupRow()) {
        if (row == 0 || (d->firstNotPairedDevice >= 0
                         && row < d->sourceModel->rowCount() - d->firstNotPairedDevice)) {
            return createIndex(row, column, d->otherGroup);
        }
    } else if (parent.row() == 0 && d->isPairedDevicesGroupVisible()) {
        int count = d->sourceModel->rowCount();
        if (d->firstBlockedDevice >= 0) {
            count = d->firstBlockedDevice;
        }
        if (d->firstNotPairedDevice >= 0) {
            count = d->firstNotPairedDevice;
        }
        if (row < count) {
            return createIndex(row, column, d->pairedGroup);
        }
    } else if (parent.row() == d->blockedGroupRow()
               && d->isBlockedDevicesGroupVisible()) {
        QModelIndex root;
        if (row < d->sourceModel->rowCount(root) - d->firstBlockedDevice) {
            return createIndex(row, column, d->blockedGroup);
        }
    }
    return QModelIndex();
}

bool BluetoothDeviceUiModelPrivate::isBlockedDevicesGroupVisible() const
{
    if (blockedDevicesHidden) {
        return false;
    }
    return firstBlockedDevice >= 0;
}

QModelIndex BluetoothDeviceUiModel::parent(const QModelIndex &child) const
{
    Q_D(const BluetoothDeviceUiModel);
    if (!child.isValid()) {
        return QModelIndex();
    }
    void *group = child.internalPointer();
    if (group == d->rootGroup || group == 0) {
        return QModelIndex();
    }
    if (group == d->pairedGroup) {
        return createIndex(0, 0, d->rootGroup);
    }
    if (group == d->otherGroup) {
        return createIndex(d->otherGroupRow(), 0, d->rootGroup);
    }
    if (group == d->blockedGroup) {
        return createIndex(d->blockedGroupRow(), 0, d->rootGroup);
    }
    return QModelIndex();
}

int BluetoothDeviceUiModel::columnCount(const QModelIndex &) const
{
    return 1;
}

bool BluetoothDeviceUiModel::isScanFinished() const
{
    return d_ptr->scanFinished;
}

void BluetoothDeviceUiModel::hideBlockedDevices(bool hide)
{
    d_ptr->blockedDevicesHidden = hide;
}

void BluetoothDeviceUiModel::setScanFinished(bool finished)
{
    if (d_ptr->scanFinished != finished) {
        d_ptr->scanFinished = finished;
    }
    if (d_ptr->sourceModel->rowCount() <= 0) {
        reset();
    }
}

int BluetoothDeviceUiModel::rowCount(const QModelIndex &parent) const
{
    Q_D(const BluetoothDeviceUiModel);
    if (!parent.isValid()) {
        if (d->isPairedDevicesGroupVisible()) {
            if (d->isBlockedDevicesGroupVisible()) {
                return 3;
            }
            return 2;
        }
        if (d->isBlockedDevicesGroupVisible()) {
            return 2;
        }
        return 1;
    }
    QObject *group = static_cast<QObject *>(parent.internalPointer());
    if (group == d->rootGroup && parent.row() == d->otherGroupRow()) {
        // the group of the other devices always has a row, for a text when it is empty
        if (d->firstNotPairedDevice < 0) {
            return 1;
        }
        if (d->firstBlockedDevice >= 0) {
            return qMax(d->firstBlockedDevice - d->firstNotPairedDevice, 1);
        }
        return qMax(d->sourceModel->rowCount() - d->firstNotPairedDevice, 1);
    }
    if (group == d->rootGroup && parent.row() == 0) {
        int count = d->sourceModel->rowCount();
        if (d->firstBlockedDevice >= 0) {
            count = d->firstBlockedDevice;
        }
        if (d->firstNotPairedDevice >= 0) {
            count = d->firstNotPairedDevice;
        }
        return qMax(count, 1);
    }
    if (group == d->rootGroup && parent.row() == d->blockedGroupRow()) {
        if (d->firstBlockedDevice < 0) {
            return 1;
        }
        return qMax(d->sourceModel->rowCount() - d->firstBlockedDevice, 1);
    }
    return 0;
}

}
