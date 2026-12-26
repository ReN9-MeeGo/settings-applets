#include "connectionlist.h"
#include "connectionlist_p.h"
#include "connectionmodel.h"
#include "connectionuimodel.h"
#include "inetsettingsmodel.h"
#include "switchwlanonconfirmation.h"
#include <offlinemode.h>
#include <MAction>
#include <MApplication>
#include <MObjectMenu>
#include <MSceneManager>
#include <MWidgetRecycler>
#include <MWindow>
#include <QFile>
#include <QItemSelectionModel>
#include <QSignalMapper>

#define BOOT_DESKTOP_FILE "/var/run/boot-desktop-visible"
#define TEXT_CELL "TextCell"
#define INVALID_INDEX_WARNING "Buggy MList in action: invalid index selected!"

Q_DECLARE_METATYPE(QModelIndex)

namespace ConnUi {

// NONMATCHING: block order and registers
MWidget *ConnectionListCellCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    if (!index.isValid()) {
        qWarning("ConnectionListCellCreator::createCell index is not valid!");
        return createListItem(recycler, TEXT_CELL);
    }
    QVariant data = index.data();
    if (data.type() == QVariant::String) {
        ConnectionListItem *item = createListItem(recycler, TEXT_CELL);
        item->setLabel(data.toString());
        item->setAcceptedMouseButtons(0);
        updateListItemMode(index, item);
        return item;
    }
    QList<QVariant> values = data.toList();
    QList<QVariant> configurations = values.at(ConnectionModel::ConfigurationColumn).toList();
    QList<QVariant> configuration = configurations.at(0).toList();
    QString name = values.at(ConnectionModel::NameColumn).toString();
    int signalStrength = values.at(ConnectionModel::SignalStrengthColumn).toInt();
    QString typeImageName = factory.dataImageName(configuration, signalStrength);
    QString securityImageName = factory.dataSecurityImageName(configuration);
    int status = values.at(ConnectionModel::StatusColumn).toInt();
    bool active = values.at(ConnectionModel::ActiveConnectionColumn).toBool();
    ConnectionListItem *item;
    if (!securityImageName.isEmpty() || active || list->drillDownIconShown) {
        QString identifier("ImageCell");
        if (active) {
            identifier.append("Progress");
        }
        if (!securityImageName.isEmpty()) {
            identifier.append("Security");
        }
        if (list->drillDownIconShown) {
            identifier.append("DrillDown");
        }
        item = createListItem(recycler, identifier);
    } else {
        item = createListItem(recycler, "NormalCell");
    }
    if (!item) {
        qWarning("ConnectionListCellCreator::createCell couldn't create cell");
        return item;
    }
    item->setTypeImageName(typeImageName);
    if (!securityImageName.isEmpty()) {
        item->setSecurityImageName(securityImageName);
    }
    if (selectionModel) {
        if (status == ConnectionModel::Connected) {
            selectionModel->select(index, QItemSelectionModel::ClearAndSelect);
        }
    } else {
        QItemSelectionModel *listSelection = list->q_ptr->selectionModel();
        if (status == ConnectionModel::Connected && list->selectedResults.isEmpty()) {
            listSelection->select(index, QItemSelectionModel::ClearAndSelect);
            list->selectedResults.append(ScanResult(configuration));
        } else if (!list->selectedResults.isEmpty()) {
            ScanResult selected = list->selectedResults[0];
            if (configuration == selected.configuration()) {
                listSelection->select(index, QItemSelectionModel::ClearAndSelect);
            }
        }
    }
    item->setLabel(name);
    updateListItemMode(index, item);
    return item;
}

void ConnectionList::scrollToSelected()
{
    d_ptr->scrollTimer.stop();
    QItemSelectionModel *selection = selectionModel();
    if (!d_ptr->followSelectionEnabled || !selection || !selection->hasSelection()) {
        return;
    }
    QItemSelection selected = selection->selection();
    if (selected.indexes().isEmpty() || !selected.indexes().at(0).isValid()) {
        qWarning("%s: Selection not valid", Q_FUNC_INFO);
        return;
    }
    d_ptr->scrollPauseTimer.start();
    scrollTo(selected.indexes().at(0), MList::EnsureVisibleHint, MList::NonAnimated);
}

void ConnectionList::setConnectionModel(ConnectionModel *model, QAbstractProxyModel *proxyModel)
{
    d_ptr->model = model;
    d_ptr->scanStarted = model->isScanning();
    delete d_ptr->proxyModel;
    if (proxyModel) {
        d_ptr->proxyModel = proxyModel;
    } else {
        d_ptr->proxyModel = new ConnectionUiModel(model, 0);
    }
    QItemSelectionModel *selectionModel = 0;
    if (d_ptr->accessPointCreationEnabled) {
        selectionModel = new QItemSelectionModel(d_ptr->proxyModel, d_ptr->proxyModel);
    }
    setCellCreator(new ConnectionListCellCreator(selectionModel, d_ptr));
    setItemModel(d_ptr->proxyModel);
    if (d_ptr->accessPointCreationEnabled) {
        setSelectionModel(selectionModel);
    } else {
        setSelectionMode(MList::SingleSelection);
    }
    d_ptr->followSelection();
    connect(this, SIGNAL(itemClicked(QModelIndex)), d_ptr, SLOT(followSelection()), Qt::UniqueConnection);
}

void ConnectionListPrivate::updateScan()
{
    bool inSwitcher = false;
    MWindow *window = MApplication::activeWindow();
    if (window) {
        connect(window, SIGNAL(switcherEntered()), this, SLOT(updateScan()), Qt::UniqueConnection);
        connect(window, SIGNAL(switcherExited()), this, SLOT(updateScan()), Qt::UniqueConnection);
        inSwitcher = window->isInSwitcher();
    } else {
        qWarning("get current active window for ConnectionList failed!");
    }
    bool enable = displayed && !inSwitcher && settings->internetEnabled();
    if (enable && !scanStarted) {
        if (!model->isScanning() && clearModelOnEnterDisplayEvent) {
            model->clear();
            selectedResults.clear();
            selectedAccessPoints.clear();
        }
        scanStarted = true;
        model->startScan();
    } else if (!enable && scanStarted) {
        scanStarted = false;
        model->stopScan();
    }
}

void ConnectionListPrivate::setAutomaticTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (createSelectedAccessPoints(index, false, true)) {
        InternetAccessPoint accessPoint = selectedAccessPoints[0];
        accessPoint.setProperty("autoconnect", true);
    }
}

void ConnectionListPrivate::setManualTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (createSelectedAccessPoints(index, false, true)) {
        InternetAccessPoint accessPoint = selectedAccessPoints[0];
        accessPoint.setProperty("autoconnect", false);
    }
}

void ConnectionListPrivate::connectionSelected(const QModelIndex &proxyIndex)
{
    if (!proxyIndex.isValid()) {
        qWarning(INVALID_INDEX_WARNING);
        return;
    }
    QModelIndex index = proxyModel->mapToSource(proxyIndex);
    if (createSelectedAccessPoints(index, !connectMapper, accessPointCreationEnabled)) {
        emit q_ptr->internetAccessPointSelected();
    }
}

void ConnectionListPrivate::editConnectionTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (createSelectedAccessPoints(index, false, accessPointCreationEnabled)) {
        emit q_ptr->internetAccessPointEditSelected();
    }
}

void ConnectionListPrivate::connectConnectionTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (!settings) {
        settings = new InetSettingsModel(this);
    }
    if (!offlineMode) {
        offlineMode = new OfflineMode(this);
    }
    bool wlanOff = !settings->internetEnabled();
    // the original asks for the status too, and does not use it
    bool offline = !wlanOff && offlineMode->currentStatus() == OfflineMode::On;
    Q_UNUSED(offline);
    if (wlanOff) {
        SwitchWlanOnConfirmation dialog;
        int result = dialog.exec();
        if (result == M::CancelButton || result == M::NoButton) {
            return;
        }
        settings->setInternetEnabled(true);
    }
    if (createSelectedAccessPoints(index, true, accessPointCreationEnabled)) {
        emit q_ptr->internetAccessPointConnectSelected();
    }
}

ConnectionList::ConnectionList(MWidget *parent)
    : MList(parent),
      d_ptr(new ConnectionListPrivate(this))
{
    qRegisterMetaType<QModelIndex>();
    setObjectName("ConnectionList");
    connect(this, SIGNAL(itemClicked(QModelIndex)),
            d_ptr, SLOT(connectionSelected(QModelIndex)), Qt::QueuedConnection);
    connect(this, SIGNAL(itemLongTapped(QModelIndex, QPointF)),
            d_ptr, SLOT(connectionLongTapped(QModelIndex, QPointF)));
    d_ptr->scrollTimer.setInterval(50);
    connect(&d_ptr->scrollTimer, SIGNAL(timeout()), this, SLOT(scrollToSelected()), Qt::QueuedConnection);
    d_ptr->scrollPauseTimer.setSingleShot(true);
    d_ptr->scrollPauseTimer.setInterval(50);
}

void ConnectionListPrivate::disconnectConnectionTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (createSelectedAccessPoints(index, false, accessPointCreationEnabled)) {
        emit q_ptr->internetAccessPointDisconnectSelected();
    }
}

void ConnectionListPrivate::forgetConnectionTriggered(int row)
{
    QModelIndex index = model->index(row, 0);
    if (createSelectedAccessPoints(index, false, true)) {
        InternetAccessPoint accessPoint = selectedAccessPoints[0];
        accessPoint.disconnect();
        accessPoint.deleteConfiguration();
    }
}

bool ConnectionListPrivate::createSelectedAccessPoints(const QModelIndex &index, bool activate, bool createAccessPoints)
{
    if (!index.isValid()) {
        qWarning("Selected index did not map to ConnectionModel index");
        return false;
    }
    selectedResults = model->connectionsAt(index.row());
    if (selectedResults.isEmpty()) {
        qWarning("No connections on selected row!");
        return false;
    }
    if (selectedResults[0].networkType().isEmpty()) {
        qWarning("Connection with empty network type selected!");
        selectedResults.clear();
        return false;
    }
    if (!createAccessPoints) {
        return true;
    }
    InternetAccessPointFactory factory;
    selectedAccessPoints.clear();
    bool failed = true;
    foreach (const ScanResult &result, selectedResults) {
        InternetAccessPoint accessPoint = factory.create(result);
        if (!accessPoint.isValid()) {
            qWarning("Unable to create iap from scan result");
            continue;
        }
        failed = false;
        selectedAccessPoints.append(accessPoint);
        if (activate) {
            model->setActiveConnection(result, selectedAccessPoints[0]);
        }
    }
    if (failed) {
        qWarning("No valid IAPs found");
        return false;
    }
    return true;
}

// NONMATCHING: !automatic is tested with one instruction less (bisim equal)
void ConnectionListPrivate::connectionLongTapped(const QModelIndex &proxyIndex, const QPointF &position)
{
    QList<QAction *> actions = q_ptr->actions();
    q_ptr->clearActions();
    foreach (QAction *action, actions) {
        delete action;
    }
    bool bootDesktopVisible = QFile(BOOT_DESKTOP_FILE).exists();
    if (!bootDesktopVisible) {
        return;
    }
    if (!proxyIndex.isValid()) {
        qWarning(INVALID_INDEX_WARNING);
        return;
    }
    QModelIndex index = proxyModel->mapToSource(proxyIndex);
    if (!index.isValid()) {
        qWarning("Selected proxy index did not map to ConnectionModel index");
        return;
    }
    int row = index.row();
    bool autoConnectable = model->data(model->index(row, ConnectionModel::AutoConnectableColumn)).toBool();
    int status = model->data(model->index(row, ConnectionModel::StatusColumn)).toInt();
    bool known = model->data(model->index(row, ConnectionModel::KnownColumn)).toBool();
    bool automatic = model->data(model->index(row, ConnectionModel::AutoConnectColumn)).toBool();
    QList<QVariant> configurations = model->data(model->index(row, ConnectionModel::ConfigurationColumn)).toList();
    QString type = model->data(model->index(row, ConnectionModel::TypeColumn)).toString();
    bool readOnly = model->data(model->index(row, ConnectionModel::ReadOnlyColumn)).toBool();
    if (known && configurations.at(0).toString().isEmpty()) {
        if (connectMapper && status == ConnectionModel::Disconnected) {
            createAction(qtTrId("qtn_conn_connect"), connectMapper, row);
        } else if (disconnectMapper && status == ConnectionModel::Connected) {
            createAction(qtTrId("qtn_conn_disconnect"), disconnectMapper, row);
        }
        if (autoConnectable) {
            if (automaticMapper && !automatic) {
                createAction(qtTrId("qtn_conn_use_automatically"), automaticMapper, row);
            }
            if (manualMapper && automatic) {
                createAction(qtTrId("qtn_conn_use_manually"), manualMapper, row);
            }
        }
        if (editMapper && !readOnly) {
            createAction(qtTrId("qtn_conn_edit"), editMapper, row);
        }
        if (forgetMapper && !(type == "GPRS") && !readOnly) {
            createAction(qtTrId("qtn_conn_forget"), forgetMapper, row);
        }
    }
    actions = q_ptr->actions();
    if (!actions.isEmpty()) {
        MObjectMenu *menu = new MObjectMenu(q_ptr);
        menu->setCursorPosition(position);
        q_ptr->sceneManager()->appearSceneWindow(menu, MSceneWindow::DestroyWhenDone);
    }
}

ConnectionListCellCreator::~ConnectionListCellCreator()
{
}

QList<InternetAccessPoint> ConnectionList::selectedInternetAccessPoints()
{
    return d_ptr->selectedAccessPoints;
}

QList<ScanResult> ConnectionList::selectedScanResults() const
{
    return d_ptr->selectedResults;
}

ConnectionListCellCreator::ConnectionListCellCreator(QItemSelectionModel *selectionModel, ConnectionListPrivate *listPrivate)
    : selectionModel(selectionModel),
      list(listPrivate)
{
}

void ConnectionList::exitDisplayEvent()
{
    d_ptr->displayed = false;
    d_ptr->updateScan();
}

ConnectionListItem *ConnectionListCellCreator::createListItem(MWidgetRecycler &recycler, const QString &identifier) const
{
    ConnectionListItem *item = qobject_cast<ConnectionListItem *>(recycler.take(identifier));
    if (!item) {
        item = new ConnectionListItem(identifier, 0);
        item->setProperty(MWidgetRecycler::RecycledObjectIdentifier, identifier);
    }
    return item;
}

void ConnectionListCellCreator::updateListItemMode(const QModelIndex &index, MListItem *item) const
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

ConnectionList::~ConnectionList()
{
}

void ConnectionList::enterDisplayEvent()
{
    d_ptr->displayed = true;
    if (!d_ptr->scanTimer->isActive()) {
        d_ptr->scanTimer->start(d_ptr->scanDelay);
        d_ptr->scanDelay = 0;
    }
}

ConnectionListPrivate::ConnectionListPrivate(ConnectionList *list)
    : QObject(list),
      q_ptr(list),
      model(0),
      proxyModel(0),
      settings(new InetSettingsModel(this)),
      offlineMode(0),
      automaticMapper(new QSignalMapper(this)),
      manualMapper(new QSignalMapper(this)),
      editMapper(0),
      connectMapper(0),
      disconnectMapper(0),
      forgetMapper(0),
      scanTimer(new QTimer(this)),
      scanDelay(500),
      scanStarted(false),
      displayed(false),
      clearModelOnEnterDisplayEvent(true),
      headerSuppressionEnabled(false),
      drillDownIconShown(false),
      accessPointCreationEnabled(true),
      followSelectionEnabled(false)
{
    connect(automaticMapper, SIGNAL(mapped(int)), this, SLOT(setAutomaticTriggered(int)));
    connect(manualMapper, SIGNAL(mapped(int)), this, SLOT(setManualTriggered(int)));
    scanTimer->setSingleShot(true);
    connect(scanTimer, SIGNAL(timeout()), this, SLOT(updateScan()));
    connect(settings, SIGNAL(internetEnabledChanged(bool)), this, SLOT(updateScan()));
}

void ConnectionList::setEditActionEnabled(bool enabled)
{
    if (enabled) {
        if (!d_ptr->editMapper) {
            d_ptr->editMapper = new QSignalMapper;
            connect(d_ptr->editMapper, SIGNAL(mapped(int)), d_ptr, SLOT(editConnectionTriggered(int)));
        }
    } else {
        if (d_ptr->editMapper) {
            delete d_ptr->editMapper;
            d_ptr->editMapper = 0;
        }
    }
}

void ConnectionList::setConnectActionEnabled(bool enabled)
{
    if (enabled) {
        if (!d_ptr->connectMapper) {
            d_ptr->connectMapper = new QSignalMapper;
            connect(d_ptr->connectMapper, SIGNAL(mapped(int)), d_ptr, SLOT(connectConnectionTriggered(int)));
            d_ptr->disconnectMapper = new QSignalMapper;
            connect(d_ptr->disconnectMapper, SIGNAL(mapped(int)), d_ptr, SLOT(disconnectConnectionTriggered(int)));
        }
    } else {
        if (d_ptr->connectMapper) {
            delete d_ptr->connectMapper;
            d_ptr->connectMapper = 0;
            delete d_ptr->disconnectMapper;
            d_ptr->disconnectMapper = 0;
        }
    }
}

void ConnectionList::setForgetActionEnabled(bool enabled)
{
    if (enabled) {
        if (!d_ptr->forgetMapper) {
            d_ptr->forgetMapper = new QSignalMapper;
            connect(d_ptr->forgetMapper, SIGNAL(mapped(int)), d_ptr, SLOT(forgetConnectionTriggered(int)));
        }
    } else {
        if (d_ptr->forgetMapper) {
            delete d_ptr->forgetMapper;
            d_ptr->forgetMapper = 0;
        }
    }
}

ConnectionListPrivate::~ConnectionListPrivate()
{
    delete connectMapper;
    delete disconnectMapper;
    delete editMapper;
    delete forgetMapper;
    delete proxyModel;
}

void ConnectionListPrivate::createAction(const QString &text, QSignalMapper *mapper, int row)
{
    MAction *action = new MAction(text, this);
    action->setLocation(MAction::ObjectMenuLocation);
    q_ptr->addAction(action);
    connect(action, SIGNAL(triggered()), mapper, SLOT(map()));
    mapper->setMapping(action, row);
}

void ConnectionListPrivate::unfollowSelection()
{
    if (scrollPauseTimer.isActive()) {
        return;
    }
    connect(q_ptr, SIGNAL(itemClicked(QModelIndex)), this, SLOT(followSelection()));
    disconnect(q_ptr, SIGNAL(panningStarted()), this, SLOT(unfollowSelection()));
    disconnect(model, SIGNAL(rowsInserted(QModelIndex, int, int)), &scrollTimer, SLOT(start()));
    disconnect(model, SIGNAL(rowsRemoved(QModelIndex, int, int)), &scrollTimer, SLOT(start()));
    scrollTimer.stop();
}

void ConnectionListPrivate::followSelection()
{
    disconnect(q_ptr, SIGNAL(itemClicked(QModelIndex)), this, SLOT(followSelection()));
    connect(model, SIGNAL(rowsInserted(QModelIndex, int, int)), &scrollTimer, SLOT(start()));
    connect(model, SIGNAL(rowsRemoved(QModelIndex, int, int)), &scrollTimer, SLOT(start()));
    connect(q_ptr, SIGNAL(panningStarted()), this, SLOT(unfollowSelection()));
}

void ConnectionListCellCreator::updateCell(const QModelIndex &, MWidget *) const
{
}

bool ConnectionList::isEditActionEnabled() const
{
    return d_ptr->editMapper != 0;
}

bool ConnectionList::isConnectActionEnabled() const
{
    return d_ptr->connectMapper != 0;
}

bool ConnectionList::isForgetActionEnabled() const
{
    return d_ptr->forgetMapper != 0;
}

bool ConnectionList::isHeaderSuppressionEnabled()
{
    return d_ptr->headerSuppressionEnabled;
}

void ConnectionList::setHeaderSuppressionEnabled(bool enabled)
{
    d_ptr->headerSuppressionEnabled = enabled;
}

void ConnectionList::setShowDrillDownIcon(bool show)
{
    d_ptr->drillDownIconShown = show;
}

bool ConnectionList::isClearModelOnEnterDisplayEvent() const
{
    return d_ptr->clearModelOnEnterDisplayEvent;
}

void ConnectionList::setClearModelOnEnterDisplayEvent(bool enabled)
{
    d_ptr->clearModelOnEnterDisplayEvent = enabled;
}

bool ConnectionList::isInternetAccessPointCreationEnabled() const
{
    return d_ptr->accessPointCreationEnabled;
}

void ConnectionList::setInternetAccessPointCreationEnabled(bool enabled)
{
    d_ptr->accessPointCreationEnabled = enabled;
}

bool ConnectionList::isFollowSelectionEnabled() const
{
    return d_ptr->followSelectionEnabled;
}

void ConnectionList::setFollowSelectionEnabled(bool enabled)
{
    d_ptr->followSelectionEnabled = enabled;
}

}
