#include "mydevicesettingssheet.h"
#include "bluetoothadapter.h"
#include "dialoghelperwidget.h"
#include "mydevicesettingsview.h"
#include <MLocale>

namespace ConnUi {

MyDeviceSettingsSheet::MyDeviceSettingsSheet(BluetoothAdapter &adapter)
    : adapter(adapter)
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_bt_manage_my_device"));
    setAcceptLabel(qtTrId("qtn_comm_save"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    initWidget();
}

MyDeviceSettingsSheet::~MyDeviceSettingsSheet()
{
}

void MyDeviceSettingsSheet::accept()
{
    if (!view->save()) {
        qWarning("%s: Unable to save settings", Q_FUNC_INFO);
        return;
    }
    SimpleSheet::accept();
    disappear();
}

void MyDeviceSettingsSheet::reject()
{
    SimpleSheet::reject();
    disappear();
}

void MyDeviceSettingsSheet::initWidget()
{
    view = new MyDeviceSettingsView(adapter, this);
    setContent(new DialogHelperWidget(view));
    connect(view, SIGNAL(mandatoryValuesProvided(bool)), this, SLOT(setAcceptEnabled(bool)));
}

}
