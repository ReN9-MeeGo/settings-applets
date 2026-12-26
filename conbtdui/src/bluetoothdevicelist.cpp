#include "bluetoothdevicelist.h"
#include "bluetoothadapter.h"
#include "bluetoothconnectionmanager.h"
#include "bluetoothdevice.h"
#include "bluetoothdeviceinfoutils.h"
#include "bluetoothdevicemodel.h"
#include "bluetoothdeviceuimodel.h"
#include <MAction>
#include <MImageWidget>
#include <MLabel>
#include <MObjectMenu>
#include <MProgressIndicator>
#include <MSceneManager>
#include <MWidgetRecycler>
#include <QDebug>
#include <QGraphicsLinearLayout>
#include <QItemSelectionModel>
#include <QSignalMapper>
#include <QTimer>
#include <simpleinformationbanner.h>

namespace ConnUi {

MWidget *BluetoothDeviceListCellCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    if (!index.isValid() || !index.model()) {
        qWarning("BluetoothDeviceListCellCreator::createCell index is not valid!");
        return createContentItem(recycler, "TextCell");
    }
    QVariant content = index.model()->data(index);
    if (!content.isValid()) {
        qWarning("BluetoothDeviceListCellCreator::createCell content is not valid! row=%i", index.row());
        return createContentItem(recycler, "TextCell");
    }
    if (content.type() == QVariant::String) {
        BluetoothDeviceContentItem *item = createContentItem(recycler, "TextCell");
        item->setLabel(content.toString());
        item->setAcceptedMouseButtons(0);
        updateContentItemMode(index, item);
        return item;
    }
    const QVariantList values = content.toList();
    bool trusted = values[3].toBool();
    bool active = values[6].toBool();
    BluetoothDeviceContentItem *item;
    if (active) {
        item = createContentItem(recycler, "ProgressCell");
    } else if (trusted) {
        item = createContentItem(recycler, "TrustedCell");
    } else {
        item = createContentItem(recycler, "NormalCell");
    }
    updateCell(index, item);
    return item;
}

BluetoothDeviceContentItem *BluetoothDeviceListCellCreator::createContentItem(MWidgetRecycler &recycler, const QString &type) const
{
    BluetoothDeviceContentItem *item = qobject_cast<BluetoothDeviceContentItem *>(recycler.take(type));
    if (!item) {
        item = new BluetoothDeviceContentItem(type);
        item->setProperty(MWidgetRecycler::RecycledObjectIdentifier, type);
    }
    return item;
}

BluetoothDeviceContentItem::BluetoothDeviceContentItem(const QString &type, QGraphicsItem *parent)
    : MListItem(parent),
      layout(0),
      label(0),
      icon(0),
      trustedIcon(0),
      spinner(0)
{
    setStyleName("CommonPanelInverted");
    setLayout(createLayout(type));
}

QGraphicsLayout *BluetoothDeviceContentItem::createLayout(const QString &type)
{
    if (layout) {
        delete layout;
        icon = 0;
        trustedIcon = 0;
        spinner = 0;
    }
    layout = new QGraphicsLinearLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    label = new MLabel;
    label->setStyleName("CommonSingleTitleInverted");
    label->setTextElide(true);
    layout->addItem(label);
    if (type == "TextCell") {
        return layout;
    }
    icon = new MImageWidget;
    icon->setStyleName("CommonMainIcon");
    icon->setVisible(false);
    layout->insertItem(0, icon);
    if (type == "TrustedCell") {
        trustedIcon = new MImageWidget("icon-m-common-locked-inverse");
        trustedIcon->setStyleName("CommonRightIcon");
        layout->addItem(trustedIcon);
        layout->setAlignment(trustedIcon, Qt::AlignVCenter);
    } else if (type == "ProgressCell") {
        spinner = new MProgressIndicator(0, MProgressIndicator::spinnerType);
        spinner->setStyleName("CommonListItemSpinnerInverted");
        spinner->setUnknownDuration(true);
        layout->addItem(spinner);
        layout->setAlignment(spinner, Qt::AlignVCenter);
    }
    return layout;
}

void BluetoothDeviceList::setBluetoothDeviceModel(BluetoothDeviceModel *model)
{
    d_ptr->deviceModel = model;
    delete d_ptr->uiModel;
    d_ptr->uiModel = new BluetoothDeviceUiModel(d_ptr->deviceModel);
    QItemSelectionModel *selectionModel = 0;
    if (d_ptr->immediateSelection) {
        selectionModel = new QItemSelectionModel(d_ptr->uiModel, d_ptr->uiModel);
    }
    setCellCreator(new BluetoothDeviceListCellCreator(selectionModel, d_ptr));
    setItemModel(d_ptr->uiModel);
    if (d_ptr->immediateSelection) {
        setSelectionModel(selectionModel);
    } else {
        setSelectionMode(MList::SingleSelection);
    }
}

void BluetoothDeviceListPrivate::deviceLongTapped(const QModelIndex &proxyIndex, const QPointF &position)
{
    QList<QAction *> actions = list->actions();
    list->clearActions();
    foreach (QAction *action, actions) {
        delete action;
    }
    if (!proxyIndex.isValid()) {
        qWarning("Buggy MList in action: invalid index selected with long tap!");
        return;
    }
    QModelIndex sourceIndex = uiModel->mapToSource(proxyIndex);
    if (!sourceIndex.isValid()) {
        qWarning("Selected proxy index did not map to BluetoothDeviceModel index");
        return;
    }
    int row = sourceIndex.row();
    bool trusted = deviceModel->data(deviceModel->index(row, BluetoothDeviceModel::TrustedColumn)).toBool();
    bool paired = deviceModel->data(deviceModel->index(row, BluetoothDeviceModel::PairedColumn)).toBool();
    bool blocked = deviceModel->data(deviceModel->index(row, BluetoothDeviceModel::BlockedColumn)).toBool();
    bool connected =
        deviceModel->data(deviceModel->index(row, BluetoothDeviceModel::ConnectedColumn)).toBool();
    bool connectable =
        deviceModel->data(deviceModel->index(row, BluetoothDeviceModel::ConnectableColumn)).toBool();
    bool usable;
    bool can = connectable;
    if (!can) {
        usable = !blocked;
    } else {
        can = usable = !blocked;
    }
    if (can) {
        if (usable) {
            bool idle = !connected;
            if (idle) {
                if (connectMapper && deviceModel->adapter()->isPowered()) {
                    createAction(qtTrId("qtn_conn_bt_connect"), connectMapper, row);
                }
            }
            if (!idle) {
                if (disconnectMapper) {
                    createAction(qtTrId("qtn_conn_bt_disconnect"), disconnectMapper, row);
                }
            }
        }
    }
    if (paired && usable) {
        if (removeMapper) {
            createAction(qtTrId("qtn_conn_bt_remove_pairing"), removeMapper, row);
        }
        if (trusted) {
            if (untrustMapper) {
                createAction(qtTrId("qtn_conn_bt_set_untrusted"), untrustMapper, row);
            }
        } else if (!trusted && trustMapper) {
            createAction(qtTrId("qtn_conn_bt_set_trusted"), trustMapper, row);
        }
    }
    if (usable) {
        createAction(qtTrId("qtn_conn_bt_block"), blockMapper, row);
    } else {
        selectedRow = sourceIndex.row();
        longTapTimer->start(1);
    }
    actions = list->actions();
    if (!actions.isEmpty()) {
        MObjectMenu *menu = new MObjectMenu(list);
        menu->setCursorPosition(position);
        list->sceneManager()->appearSceneWindow(menu, MSceneWindow::DestroyWhenDone);
    }
}

void BluetoothDeviceListCellCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
if (!index.isValid() || !index.model()) {
qWarning("BluetoothDeviceListCellCreator::updateCell index is not valid!");
return;
}

    BluetoothDeviceContentItem *item = qobject_cast<BluetoothDeviceContentItem *>(cell);
    if (!item) {
        return;
    }
    QVariant content = index.model()->data(index);
    if (!content.isValid()) {
        qWarning("BluetoothDeviceListCellCreator::updateCell content is not valid! row=%i", index.row());
        return;
    }
    const QVariantList values = content.toList();
    QString name = values[BluetoothDeviceModel::NameColumn].toString();
    unsigned int classOfDevice = values[BluetoothDeviceModel::ClassOfDeviceColumn].toUInt();
    bool connected = values[BluetoothDeviceModel::ConnectedColumn].toBool();
    item->setClassOfDevice(classOfDevice);
    item->setLabel(name);
    if (selectionModel && !list->deviceModel->isDeletingPairingDevice()) {
        if (connected) {
            selectionModel->select(index, QItemSelectionModel::Select);
        } else {
            selectionModel->select(index, QItemSelectionModel::Deselect);
        }
    } else if (!list->deviceModel->isDeletingPairingDevice()) {
        QItemSelectionModel *model = list->list->selectionModel();
        if (list->selectedDevice) {
            QString address = values[BluetoothDeviceModel::AddressColumn].toString();
            if (list->selectedDevice->address() == address) {
                model->select(index, QItemSelectionModel::ClearAndSelect);
            }
        }
    }
    updateContentItemMode(index, item);
}

void BluetoothDeviceListPrivate::blockActionTriggered(int row)
{
    BluetoothDevice *device = deviceModel->deviceFromList(row);
    addressToBlock = device->address();
    if (device->path().isEmpty()) {
        BluetoothAdapter *adapter = deviceModel->adapter();
        if (deviceModel->adapter()) {
            connect(adapter, SIGNAL(deviceCreated(BluetoothDevice)), this, SLOT(blockDevice(BluetoothDevice)));
            adapter->startCreatingDevice(*device);
        }
    } else {
        blockDevice(*device);
    }
}

void BluetoothDeviceListPrivate::blockDevice(const BluetoothDevice &device)
{
    BluetoothAdapter *adapter = deviceModel->adapter();
    if (!adapter) {
        return;
    }
    if (device.address() != addressToBlock) {
        qWarning("BluetoothDeviceListPrivate::blockDevice() called for wrong device %s",
                 device.address().toAscii().constData());
        return;
    }
    if (sender() == adapter) {
        QObject::disconnect(adapter, SIGNAL(deviceCreated(BluetoothDevice)),
                            this, SLOT(blockDevice(BluetoothDevice)));
    }
    if (!addressToBlock.isNull()) {
        addressToBlock = QString();
    }
    delete deviceToBlock;
    deviceToBlock = new BluetoothDevice(device);
    if (deviceToBlock->isConnected()) {
        connect(deviceToBlock, SIGNAL(propertyChanged(QString)), this, SLOT(blockDisconnectedDevice()));
        deviceToBlock->disconnect();
        return;
    }
    blockDisconnectedDevice();
}

void BluetoothDeviceListPrivate::connectionFailed(const QString &)
{
    BluetoothConnectionManager *manager = qobject_cast<BluetoothConnectionManager *>(sender());
    if (manager) {
        const BluetoothDevice &device = manager->device();
        SimpleInformationBanner::show(qtTrId("qtn_conn_bt_connection_failed").arg(device.name()),
                                      "icon-m-bluetooth");
        manager->deleteLater();
    }
    emit list->connectingStopped();
}

void BluetoothDeviceContentItem::setClassOfDevice(unsigned int classOfDevice)
{
    QString iconId = BluetoothDeviceInfoUtils::codIconId(classOfDevice);
    if (icon->image() != iconId) {
        icon->setImage(iconId);
        icon->setVisible(true);
    }
}

BluetoothDeviceList::BluetoothDeviceList(MWidget *parent)
    : MList(parent),
      d_ptr(new BluetoothDeviceListPrivate(this))
{
    setViewType("fast");
    setShowGroups(true);
    setColumns(1);
    setObjectName("BluetoothDeviceList");
    connect(this, SIGNAL(itemClicked(QModelIndex)), d_ptr, SLOT(deviceSelected(QModelIndex)));
    connect(this, SIGNAL(itemLongTapped(QModelIndex, QPointF)), d_ptr, SLOT(deviceLongTapped(QModelIndex, QPointF)));
}

BluetoothDeviceListCellCreator::~BluetoothDeviceListCellCreator()
{
}

BluetoothDeviceContentItem::BluetoothDeviceContentItem(QGraphicsItem *parent)
    : MListItem(parent),
      layout(0),
      label(0),
      icon(0),
      trustedIcon(0),
      spinner(0)
{
}

BluetoothDeviceListCellCreator::BluetoothDeviceListCellCreator(QItemSelectionModel *selectionModel, BluetoothDeviceListPrivate *list)
    : selectionModel(selectionModel),
      list(list)
{
}

BluetoothDeviceContentItem::~BluetoothDeviceContentItem()
{
}

void BluetoothDeviceContentItem::setLabel(const QString &text)
{
    label->setText(text);
    setObjectName(text);
}

void BluetoothDeviceListCellCreator::updateContentItemMode(const QModelIndex &index, MListItem *item) const
{
    int row = index.row();
    int rows = index.model()->rowCount(index.parent());
    if (rows > 1) {
        if (row == 0) {
            item->setLayoutPosition(M::VerticalTopPosition);
        } else if (row < rows - 1) {
            item->setLayoutPosition(M::VerticalCenterPosition);
        } else {
            item->setLayoutPosition(M::VerticalBottomPosition);
        }
    } else {
        item->setLayoutPosition(M::DefaultPosition);
    }
}

BluetoothDeviceList::~BluetoothDeviceList()
{
}

BluetoothDeviceListPrivate::~BluetoothDeviceListPrivate()
{
    delete uiModel;
    delete deviceToBlock;
    delete selectedDevice;
}

void BluetoothDeviceList::setScanFinished(bool finished)
{
    d_ptr->uiModel->setScanFinished(finished);
}

void BluetoothDeviceList::hideBlockedDevices(bool hide)
{
    d_ptr->uiModel->hideBlockedDevices(hide);
}

BluetoothDevice BluetoothDeviceList::selectedBluetoothDevice() const
{
    if (d_ptr->selectedDevice) {
        return *d_ptr->selectedDevice;
    }
    return BluetoothDevice();
}

BluetoothDeviceListPrivate::BluetoothDeviceListPrivate(BluetoothDeviceList *list)
    : QObject(list),
      list(list),
      deviceModel(0),
      uiModel(0),
      deviceToBlock(0),
      selectedDevice(0),
      immediateSelection(true)
{
    trustMapper = new QSignalMapper(this);
    untrustMapper = new QSignalMapper(this);
    connectMapper = new QSignalMapper(this);
    disconnectMapper = new QSignalMapper(this);
    removeMapper = new QSignalMapper(this);
    blockMapper = new QSignalMapper(this);
    longTapTimer = new QTimer(this);
    connect(trustMapper, SIGNAL(mapped(int)), this, SLOT(setTrustedActionTriggered(int)));
    connect(untrustMapper, SIGNAL(mapped(int)), this, SLOT(setUntrustedActionTriggered(int)));
    connect(connectMapper, SIGNAL(mapped(int)), this, SLOT(connectActionTriggered(int)));
    connect(disconnectMapper, SIGNAL(mapped(int)), this, SLOT(disconnectActionTriggered(int)));
    connect(removeMapper, SIGNAL(mapped(int)), this, SLOT(removePairingActionsTriggered(int)));
    connect(blockMapper, SIGNAL(mapped(int)), this, SLOT(blockActionTriggered(int)));
    connect(longTapTimer, SIGNAL(timeout()), this, SLOT(longTapTimeout()));
}

void BluetoothDeviceListPrivate::createAction(const QString &text, QSignalMapper *mapper, int row)
{
    MAction *action = new MAction(text, this);
    action->setLocation(MAction::ObjectMenuLocation);
    list->addAction(action);
    connect(action, SIGNAL(triggered()), mapper, SLOT(map()));
    mapper->setMapping(action, row);
}

void BluetoothDeviceListPrivate::setTrustedActionTriggered(int row)
{
    deviceModel->deviceFromList(row)->setTrusted(true);
}

void BluetoothDeviceListPrivate::setUntrustedActionTriggered(int row)
{
    deviceModel->deviceFromList(row)->setTrusted(false);
}

void BluetoothDeviceListPrivate::connectActionTriggered(int row)
{
    BluetoothDevice *device = deviceModel->deviceFromList(row);
    BluetoothConnectionManager *manager = new BluetoothConnectionManager(*device);
    connect(manager, SIGNAL(connected()), this, SLOT(deviceConnectionFinished()));
    connect(manager, SIGNAL(connectionFailed(QString)), this, SLOT(connectionFailed(QString)));
    emit list->connectingStarted();
    manager->connect();
}

void BluetoothDeviceListPrivate::disconnectActionTriggered(int row)
{
    BluetoothDevice *device = deviceModel->deviceFromList(row);
    BluetoothConnectionManager *manager = new BluetoothConnectionManager(*device);
    connect(manager, SIGNAL(disconnected()), this, SLOT(deviceConnectionFinished()));
    connect(manager, SIGNAL(disconnectionFailed(QString)), this, SLOT(deviceConnectionFinished()));
    manager->disconnect();
}

void BluetoothDeviceListPrivate::removePairingActionsTriggered(int row)
{
    BluetoothDevice *device = deviceModel->deviceFromList(row);
    deviceModel->adapter()->removeDevice(*device);
}

void BluetoothDeviceListPrivate::deviceConnectionFinished()
{
    BluetoothConnectionManager *manager = qobject_cast<BluetoothConnectionManager *>(sender());
    if (manager) {
        manager->deleteLater();
    }
    emit list->connectingStopped();
}

void BluetoothDeviceListPrivate::deviceSelected(const QModelIndex &proxyIndex)
{
    if (!proxyIndex.isValid()) {
        qWarning("Buggy MList in action: invalid index selected!");
        return;
    }
    QModelIndex sourceIndex = uiModel->mapToSource(proxyIndex);
    if (!sourceIndex.isValid()) {
        qWarning("Selected proxy index did not map to BluetoothDeviceModel index");
        return;
    }
    delete selectedDevice;
    selectedRow = sourceIndex.row();
    BluetoothDevice *device = deviceModel->deviceFromList(sourceIndex.row());
    selectedDevice = new BluetoothDevice(*device);
    emit list->bluetoothdeviceSelected(*selectedDevice);
}

void BluetoothDeviceListPrivate::blockDisconnectedDevice()
{
    if (deviceToBlock && !deviceToBlock->isConnected()) {
        QObject::disconnect(deviceToBlock, SIGNAL(propertyChanged(QString)),
                            this, SLOT(blockDisconnectedDevice()));
        deviceToBlock->setBlocked(true);
        delete deviceToBlock;
        deviceToBlock = 0;
    }
}

void BluetoothDeviceListPrivate::longTapTimeout()
{
    longTapTimer->stop();
    emit list->bluetoothdeviceSelected(*deviceModel->deviceFromList(selectedRow));
}

bool BluetoothDeviceList::immediateSelectionEnabled() const
{
    return d_ptr->immediateSelection;
}

void BluetoothDeviceList::setImmediateSelectionEnabled(bool enabled)
{
    d_ptr->immediateSelection = enabled;
}

}
