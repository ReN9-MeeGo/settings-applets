#include "bluetoothdeviceselectionsheet.h"
#include "bluetoothdeviceselectionsheet_p.h"
#include "bluetoothadapter.h"
#include "bluetoothdevice.h"
#include "bluetoothdevicelist.h"
#include "bluetoothdevicemodel.h"
#include <MApplication>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MWidget>
#include <MWindow>
#include <QDebug>
#include <QTimer>
#include "dialoghelperwidget.h"

namespace ConnUi {

void BluetoothDeviceSelectionSheetPrivate::adapterPropertyChanged(const QString &property)
{
    Q_Q(BluetoothDeviceSelectionSheet);
    if (property == "powered") {
        if (!adapter->isPowered()) {
            list->setScanFinished(true);
        }
        updateDiscovery();
    } else if (property == "discovering") {
        list->setScanFinished(!adapter->isDiscovering());
        q->setProgressIndicatorVisible(adapter->isDiscovering());
    }
}

BluetoothDeviceSelectionSheet::BluetoothDeviceSelectionSheet(BluetoothAdapter *adapter, QMap<QString, QVariant> filter)
    : d_ptr(new BluetoothDeviceSelectionSheetPrivate(this, adapter))
{
    Q_D(BluetoothDeviceSelectionSheet);
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_bt_select_device"));
    setAcceptLabel(qtTrId("qtn_comm_command_continue"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    setAcceptEnabled(false);
    d->filter = filter;
    createContent();
}

void BluetoothDeviceSelectionSheet::createContent()
{
    Q_D(BluetoothDeviceSelectionSheet);
    MWidget *widget = new MWidget;
    d->model = new BluetoothDeviceModel(d->adapter, this);
    d->model->setFilter(d->filter);
    d->list = new BluetoothDeviceList(0);
    d->list->setImmediateSelectionEnabled(false);
    d->list->setBluetoothDeviceModel(d->model);
    d->list->hideBlockedDevices(true);
    QObject::disconnect(d->list, SIGNAL(itemLongTapped(QModelIndex, QPointF)), 0, 0);
    connect(d->list, SIGNAL(bluetoothdeviceSelected(BluetoothDevice)),
            d, SLOT(deviceSelectedFromList(BluetoothDevice)));
    connect(this, SIGNAL(appeared()), d, SLOT(sheetAppeared()));
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    d->normalPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    d->normalPolicy->setSpacing(0);
    d->normalPolicy->addItem(d->list);
    d->pendingPolicy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    d->pendingPolicy->setSpacing(0);
    MLabel *label = new MLabel(qtTrId("qtn_conn_bt_send_another"));
    label->setStyleName("CommonSubText");
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);
    d->pendingPolicy->addItem(label);
    setContent(new DialogHelperWidget(widget));
}

BluetoothDeviceSelectionSheetPrivate::~BluetoothDeviceSelectionSheetPrivate()
{
}

BluetoothDeviceSelectionSheetPrivate::BluetoothDeviceSelectionSheetPrivate(BluetoothDeviceSelectionSheet *sheet,
                                                                           BluetoothAdapter *adapter)
    : QObject(sheet),
      q_ptr(sheet),
      adapter(adapter),
      model(0),
      list(0),
      normalPolicy(0),
      pendingPolicy(0),
      appeared(false),
      displayed(false),
      discovering(false)
{
    connect(adapter, SIGNAL(adapterValid()), this, SLOT(updateDiscovery()));
    connect(adapter, SIGNAL(propertyChanged(QString)), this, SLOT(adapterPropertyChanged(QString)));
}

void BluetoothDeviceSelectionSheetPrivate::sheetAppeared()
{
    appeared = true;
    updateDiscovery();
}

void BluetoothDeviceSelectionSheet::exitDisplayEvent()
{
    d_ptr->displayed = false;
    d_ptr->updateDiscovery();
}

void BluetoothDeviceSelectionSheet::setPending(bool pending)
{
    Q_D(BluetoothDeviceSelectionSheet);
    if (pending) {
        if (isPending()) {
            return;
        }
        d->pendingPolicy->activate();
    } else {
        if (!isPending()) {
            return;
        }
        d->normalPolicy->activate();
    }
    setProgressIndicatorVisible(pending);
    d->updateDiscovery();
}

void BluetoothDeviceSelectionSheetPrivate::updateDiscovery()
{
    Q_Q(BluetoothDeviceSelectionSheet);
    if (!adapter || !adapter->isPowered() || !appeared) {
        return;
    }
    bool inSwitcher = false;
    MWindow *window = MApplication::activeWindow();
    if (window) {
        connect(window, SIGNAL(switcherEntered()), this, SLOT(updateDiscovery()), Qt::UniqueConnection);
        connect(window, SIGNAL(switcherExited()), this, SLOT(updateDiscovery()), Qt::UniqueConnection);
        inSwitcher = window->isInSwitcher();
    }
    if (displayed && !q->isPending() && !inSwitcher && !discovering) {
        adapter->startDiscovery();
        discovering = true;
    } else if (discovering) {
        adapter->stopDiscovery();
        discovering = false;
    }
}

void BluetoothDeviceSelectionSheetPrivate::deviceSelectedFromList(const BluetoothDevice &)
{
    q_ptr->setAcceptEnabled(true);
}

BluetoothDeviceSelectionSheet::~BluetoothDeviceSelectionSheet()
{
    d_ptr = 0;
}

void BluetoothDeviceSelectionSheet::done(bool accepted)
{
    Q_D(BluetoothDeviceSelectionSheet);
    if (!accepted) {
        SimpleSheet::done(false);
        return;
    }
    SimpleSheet::done(true);
    emit deviceSelectionFinished(d->list->selectedBluetoothDevice());
}

void BluetoothDeviceSelectionSheet::enterDisplayEvent()
{
    d_ptr->displayed = true;
    QTimer::singleShot(0, d_ptr, SLOT(updateDiscovery()));
}

bool BluetoothDeviceSelectionSheet::isPending() const
{
    if (!d_ptr->pendingPolicy) {
        qWarning("Cannot query the sheet for the pending state because pending policy is not set");
        return false;
    }
    return d_ptr->pendingPolicy->isActive();
}

void BluetoothDeviceSelectionSheet::setScanFinished(bool finished)
{
    d_ptr->list->setScanFinished(finished);
}

bool BluetoothDeviceSelectionSheet::isInSwitcher() const
{
    MWindow *window = MApplication::activeWindow();
    return window && window->isInSwitcher();
}

}
