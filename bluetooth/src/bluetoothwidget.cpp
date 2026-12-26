#include "bluetoothwidget.h"
#include "bluetoothapplet.h"
#include "bluetoothsettingsview.h"
#include "dialoghelperwidget.h"
#include "headerpanel.h"
#include "simplesheet.h"
#include <QGraphicsLinearLayout>

namespace ConnUi {

BluetoothWidget::BluetoothWidget(BluetoothApplet *applet, BluetoothAdapter *adapter, QGraphicsWidget *parent)
    : DcpWidget(parent),
      applet(applet)
{
    initWidget(adapter);
}

BluetoothWidget::~BluetoothWidget()
{
}

void BluetoothWidget::initWidget(BluetoothAdapter *adapter)
{
    HeaderPanel *header = new HeaderPanel(qtTrId("qtn_conn_bluetooth"));

    BluetoothSettingsView *view = new BluetoothSettingsView(adapter);
    connect(view, SIGNAL(myDeviceSelected()), this, SLOT(showMyDeviceSettingsPage()));
    connect(view, SIGNAL(deviceListSelected()), this, SLOT(showDeviceListPage()));

    MWidget *content = new MWidget;
    QGraphicsLinearLayout *contentLayout = new QGraphicsLinearLayout(Qt::Vertical);
    content->setLayout(contentLayout);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    contentLayout->addItem(header);
    contentLayout->addItem(view);

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(new DialogHelperWidget(content));
    layout->addStretch();
    setLayout(layout);
}

QString BluetoothWidget::title() const
{
    return qtTrId("qtn_conn_bluetooth");
}

void BluetoothWidget::showMyDeviceSettingsPage()
{
    SimpleSheet *sheet = applet->myDeviceSettingsWindow();
    if (!sheet) {
        qWarning("BluetoothWidget: Unable to create MyDeviceSettingsWindow");
        return;
    }
    sheet->appear(MSceneWindow::DestroyWhenDone);
}

void BluetoothWidget::showDeviceListPage()
{
    emit changeWidget(BluetoothApplet::DeviceListPage);
}

}
