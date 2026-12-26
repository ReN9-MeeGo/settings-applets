#include "devicelistwidget.h"
#include "bluetoothadapter.h"
#include "bluetoothapplet.h"
#include "bluetoothdevice.h"
#include "bluetoothdevicelist.h"
#include "bluetoothdevicemodel.h"
#include "bluetoothpairingprocess.h"
#include "dialoghelperwidget.h"
#include "simplenotification.h"
#include "simplesheet.h"
#include <MApplication>
#include <MApplicationWindow>
#include <MLabel>
#include <MMessageBox>
#include <QDBusConnection>
#include <QGraphicsLinearLayout>
#include <QTimer>

namespace ConnUi {

DeviceListWidget::DeviceListWidget(BluetoothApplet *applet, BluetoothAdapter *adapter, QGraphicsWidget *parent)
    : DcpWidget(parent),
      applet(applet),
      adapter(adapter),
      device(0),
      model(0),
      list(0),
      pairingProcess(new BluetoothPairingProcess(this)),
      connecting(false),
      discovering(false),
      nfcPairing(false)
{
    connect(pairingProcess, SIGNAL(started()), this, SLOT(pairingStarted()));
    connect(pairingProcess, SIGNAL(finished()), this, SLOT(updateDiscovery()));
    connect(adapter, SIGNAL(propertyChanged(QString)), this, SLOT(adapterPropertyChanged(QString)));
    connect(adapter, SIGNAL(adapterInvalid()), this, SLOT(adapterDisappeared()));
    connect(adapter, SIGNAL(adapterValid()), this, SLOT(adapterAppeared()));
    QDBusConnection::systemBus().connect("", "/com/nokia/nfc_ui", "com.nokia.nfc_ui", "NfcPairingStarts", "",
                                         this, SLOT(nfcPairingStarted()));
    QDBusConnection::systemBus().connect("", "/com/nokia/nfc_ui", "com.nokia.nfc_ui", "NfcPairingFinished", "",
                                         this, SLOT(nfcPairingFinished()));
    initWidget();

    MApplicationWindow *window = MApplication::activeApplicationWindow();
    if (window) {
        connect(window, SIGNAL(switcherEntered()), this, SLOT(updateDiscovery()));
        connect(window, SIGNAL(switcherExited()), this, SLOT(updateDiscovery()));
    }
    QTimer::singleShot(500, this, SLOT(updateDiscovery()));
}

void DeviceListWidget::initWidget()
{
    MLabel *header = new MLabel(title());
    header->setStyleName("CommonHeader");

    model = new BluetoothDeviceModel(adapter, this);
    list = new BluetoothDeviceList(this);
    list->setBluetoothDeviceModel(model);
    connect(list, SIGNAL(bluetoothdeviceSelected(BluetoothDevice)),
            this, SLOT(deviceSelectedFromList(BluetoothDevice)));
    connect(list, SIGNAL(connectingStarted()), this, SLOT(connectingStarted()));
    connect(list, SIGNAL(connectingStopped()), this, SLOT(connectingStopped()));

    MWidget *content = new MWidget;
    QGraphicsLinearLayout *contentLayout = new QGraphicsLinearLayout(Qt::Vertical);
    content->setLayout(contentLayout);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    contentLayout->addItem(header);
    contentLayout->addItem(list);

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(new DialogHelperWidget(content));
    layout->addStretch();
    setLayout(layout);
}

DeviceListWidget::~DeviceListWidget()
{
    QDBusConnection::systemBus().disconnect("", "/com/nokia/nfc_ui", "com.nokia.nfc_ui", "NfcPairingStarts", "",
                                            this, SLOT(nfcPairingStarted()));
    QDBusConnection::systemBus().disconnect("", "/com/nokia/nfc_ui", "com.nokia.nfc_ui", "NfcPairingFinished", "",
                                            this, SLOT(nfcPairingFinished()));
    if (discovering) {
        adapter->stopDiscovery();
    }
    delete device;
}

BluetoothDevice DeviceListWidget::selectedDevice() const
{
    if (!device) {
        qWarning("DeviceListWidget::selectedDevice() called without selected device!");
        return BluetoothDevice();
    }
    return *device;
}

QString DeviceListWidget::title() const
{
    return qtTrId("qtn_conn_bluetooth_devices");
}

void DeviceListWidget::deviceSelectedFromList(const BluetoothDevice &selected)
{
    const BluetoothDevice *pairingDevice = model->pairingDevice();
    if (pairingDevice) {
        if (*pairingDevice == selected) {
            if (pairingProcess->isPairing()) {
                SimpleNotification::show("x-nokia.bluetooth", QString(), qtTrId("qtn_conn_bt_pairing_ongoing"));
            } else {
                SimpleNotification::show("x-nokia.bluetooth", QString(), qtTrId("qtn_conn_bt_pair_fail_too_little_time"));
            }
            return;
        }
    }
    delete device;
    device = new BluetoothDevice(selected);
    if (device->isBlocked()) {
        MMessageBox messageBox(qtTrId("qtn_conn_bt_remove_block_q"),
                               qtTrId("qtn_conn_bt_remove_block_i").arg(selected.name()),
                               M::YesButton | M::NoButton);
        messageBox.exec();
        // As in the original, though the buttons are Yes and No.
        if (messageBox.result() == M::OkButton) {
            device->setBlocked(false);
        }
    } else if (device->isPaired()) {
        SimpleSheet *sheet = applet->pairedDeviceSettingsWindow();
        if (sheet) {
            sheet->appear(MSceneWindow::DestroyWhenDone);
        } else {
            qWarning("BluetoothApplet: Unable to create PairedDeviceSettingsSheet");
        }
    } else {
        if (pairingDevice) {
            adapter->cancelDeviceCreation(*pairingDevice);
        }
        pairingProcess->start(selected);
    }
}

void DeviceListWidget::pairingStarted()
{
    updateDiscovery();
    if (device) {
        model->setPairingDevice(device);
    }
}

bool DeviceListWidget::back()
{
    if (discovering) {
        adapter->stopDiscovery();
        discovering = false;
    }
    return true;
}

void DeviceListWidget::connectingStarted()
{
    connecting = true;
    updateDiscovery();
}

void DeviceListWidget::connectingStopped()
{
    connecting = false;
    updateDiscovery();
}

void DeviceListWidget::enterDisplayEvent()
{
    updateDiscovery();
}

void DeviceListWidget::exitDisplayEvent()
{
    updateDiscovery();
}

void DeviceListWidget::adapterPropertyChanged(const QString &property)
{
    if (property == "powered") {
        updateDiscovery();
        list->setScanFinished(!adapter->isPowered());
    }
    if (property == "discovering") {
        list->setScanFinished(!adapter->isDiscovering());
    }
}

void DeviceListWidget::adapterAppeared()
{
    updateDiscovery();
}

void DeviceListWidget::nfcPairingStarted()
{
    nfcPairing = true;
    updateDiscovery();
}

void DeviceListWidget::nfcPairingFinished()
{
    nfcPairing = false;
    updateDiscovery();
}

void DeviceListWidget::updateDiscovery()
{
    if (!adapter || !adapter->isPowered()) {
        return;
    }
    bool onDisplay = isOnDisplay();
    bool pairing = pairingProcess->isPairing();
    bool inSwitcher = MApplication::activeApplicationWindow()
        && MApplication::activeApplicationWindow()->isInSwitcher();
    const bool idle = !pairing;
    if (onDisplay && !inSwitcher && idle && !connecting && !nfcPairing) {
        if (!discovering) {
            adapter->startDiscovery();
            discovering = true;
        }
    } else if (discovering) {
        adapter->stopDiscovery();
        discovering = false;
    }
}

void DeviceListWidget::adapterDisappeared()
{
    discovering = false;
}

}
