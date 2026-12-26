#include "paireddevicesettingssheet.h"
#include "bluetoothadapter.h"
#include "dialoghelperwidget.h"
#include "paireddevicesettingsview.h"
#include <MLocale>

namespace ConnUi {

PairedDeviceSettingsSheet::PairedDeviceSettingsSheet(BluetoothDevice device, BluetoothAdapter *adapter)
    : device(device),
      adapter(adapter)
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_bt_manage_paired"));
    setAcceptLabel(qtTrId("qtn_comm_save"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    initWidget();
}

PairedDeviceSettingsSheet::~PairedDeviceSettingsSheet()
{
}

void PairedDeviceSettingsSheet::accept()
{
    if (!view->save()) {
        qWarning("PairedDeviceSettingsSheet: unable to save settings");
        return;
    }
    SimpleSheet::accept();
    disappear();
}

void PairedDeviceSettingsSheet::reject()
{
    SimpleSheet::reject();
    disappear();
}

void PairedDeviceSettingsSheet::initWidget()
{
    view = new PairedDeviceSettingsView(device, adapter, this);
    connect(view, SIGNAL(pairingRemoved()), this, SLOT(reject()));
    connect(view, SIGNAL(mandatoryValuesProvided(bool)), this, SLOT(setAcceptEnabled(bool)));
    setContent(new DialogHelperWidget(view));
}

}
