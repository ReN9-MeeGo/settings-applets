#include "bluetoothapplet.h"
#include "bluetoothadapter.h"
#include "bluetoothbrief.h"
#include "bluetoothdevice.h"
#include "bluetoothwidget.h"
#include "devicelistwidget.h"
#include "mydevicesettingssheet.h"
#include "paireddevicesettingssheet.h"
#include <MAction>
#include <MLocale>

Q_EXPORT_PLUGIN2(bluetoothapplet, ConnUi::BluetoothApplet)

namespace ConnUi {

BluetoothApplet::BluetoothApplet()
    : adapter(0)
{
    adapter = BluetoothAdapter::defaultAdapter();
}

BluetoothApplet::~BluetoothApplet()
{
    delete adapter;
}

void BluetoothApplet::init()
{
    MLocale locale;
    locale.installTrCatalog("conn-dui-bluetooth");
    MLocale::setDefault(locale);
}

DcpWidget *BluetoothApplet::constructWidget(int widgetId)
{
    if (widgetId == DeviceListPage) {
        return deviceListPage();
    }
    return mainPage();
}

DcpWidget *BluetoothApplet::mainPage()
{
    if (!mainWidget) {
        mainWidget = new BluetoothWidget(this, adapter);
    }
    return mainWidget;
}

DcpWidget *BluetoothApplet::deviceListPage()
{
    if (!deviceListWidget) {
        if (!adapter) {
            qWarning("BluetoothApplet: could not get a bluetooth adapter for Device list");
            return 0;
        }
        deviceListWidget = new DeviceListWidget(this, adapter);
    }
    return deviceListWidget;
}

void BluetoothApplet::launchEditor(const QString &address)
{
    if (!mainWidget && !pairedDeviceSheet && !myDeviceSheet) {
        qWarning("launchEditor() called, but no widget active!");
        return;
    }
    BluetoothDevice device = adapter->deviceForAddress(address);
    if (!device.isValid()) {
        qWarning("launchEditor() called, but device %s does not exist.", address.toUtf8().constData());
        return;
    }
    if (myDeviceSheet) {
        myDeviceSheet->reject();
    }
    if (pairedDeviceSheet) {
        pairedDeviceSheet->reject();
    }
    if (mainWidget) {
        SimpleSheet *sheet = pairedDeviceSettingsWindow();
        if (sheet) {
            sheet->appear(MSceneWindow::DestroyWhenDone);
        } else {
            qWarning("BluetoothApplet: Unable to create PairedDeviceSettingsSheet");
        }
    }
}

SimpleSheet *BluetoothApplet::pairedDeviceSettingsWindow()
{
    if (!pairedDeviceSheet && mainWidget) {
        BluetoothDevice device = deviceListWidget->selectedDevice();
        if (device.isValid()) {
            pairedDeviceSheet = new PairedDeviceSettingsSheet(device, adapter);
        }
    }
    return pairedDeviceSheet;
}

SimpleSheet *BluetoothApplet::myDeviceSettingsWindow()
{
    if (!myDeviceSheet) {
        if (adapter) {
            myDeviceSheet = new MyDeviceSettingsSheet(*adapter);
        } else {
            qWarning("BluetoothApplet: couldn't get a bluetooth adapter");
            return 0;
        }
    }
    return myDeviceSheet;
}

DcpBrief *BluetoothApplet::constructBrief(int partId)
{
    return new BluetoothBrief(partId);
}

QString BluetoothApplet::title() const
{
    return QString();
}

QVector<MAction *> BluetoothApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

}
