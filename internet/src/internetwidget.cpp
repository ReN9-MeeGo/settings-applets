#include "internetwidget.h"
#include "changetomanualdialog.h"
#include "connectionwatcher.h"
#include "dialoghelperwidget.h"
#include "headerpanel.h"
#include "inetsettingsmodel.h"
#include "internetapplet.h"
#include "internetsettingsview.h"
#include "internetstatuswidget.h"
#include "simplesheet.h"
#include <MButton>
#include <MSeparator>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QGraphicsLinearLayout>
#include <icd/dbus_api.h>

namespace ConnUi {

void InternetWidget::initWidget()
{
    watcher = new ConnectionWatcher(this);
    connect(watcher, SIGNAL(connecting(InternetAccessPoint)), this, SLOT(connected(InternetAccessPoint)));
    connect(watcher, SIGNAL(connected(InternetAccessPoint)), this, SLOT(connected(InternetAccessPoint)));
    connect(watcher, SIGNAL(disconnecting(InternetAccessPoint)), this, SLOT(disconnected(InternetAccessPoint)));
    connect(watcher, SIGNAL(disconnected(InternetAccessPoint)), this, SLOT(disconnected(InternetAccessPoint)));

    InternetStatusWidget *status = new InternetStatusWidget;
    status->setAcceptedMouseButtons(0);

    InternetSettingsView *settings = new InternetSettingsView(new InetSettingsModel);
    connect(settings, SIGNAL(editConnectionsClicked()), this, SLOT(openKnownNetworks()));
    connect(settings, SIGNAL(createNewConnectionClicked()), this, SLOT(openCreateNewConnection()));
    connect(settings, SIGNAL(connectToClicked()), this, SLOT(openSelectConnectionDialog()));
    connect(settings, SIGNAL(dataCountersClicked()), this, SLOT(openDataCounters()));

    HeaderPanel *header = new HeaderPanel(qtTrId("qtn_conn_ic"));

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonItemDivider");

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");

    connectButton = new MButton(qtTrId("qtn_conn_connect"));
    connectButton->setStyleName("CommonSingleButton");
    connect(connectButton, SIGNAL(clicked(bool)), this, SLOT(connectButtonClicked()));

    MWidget *content = new MWidget;
    QGraphicsLinearLayout *contentLayout = new QGraphicsLinearLayout(Qt::Vertical, content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    contentLayout->addItem(header);
    contentLayout->addItem(status);
    contentLayout->addItem(connectButton);
    contentLayout->setAlignment(connectButton, Qt::AlignHCenter);
    contentLayout->addItem(spacer);
    contentLayout->addItem(separator);
    contentLayout->addItem(settings);
    contentLayout->addStretch();

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->addItem(new DialogHelperWidget(content));
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
}

void InternetWidget::connected(const InternetAccessPoint &iap)
{
    accessPoint = iap;
    connectButton->setText(qtTrId("qtn_conn_disconnect"));
}

void InternetWidget::connectButtonClicked()
{
    if (accessPoint.isValid()) {
        if (accessPoint.isAutoConnect()) {
            ChangeToManualDialog *dialog = new ChangeToManualDialog;
            connect(dialog, SIGNAL(finished(int)), this, SLOT(changeToManualDialogFinished(int)));
            dialog->appear(MSceneWindow::DestroyWhenDone);
        } else {
            accessPoint.disconnect();
        }
    } else {
        openSelectConnectionDialog();
    }
}

InternetWidget::InternetWidget(InternetApplet *applet, QGraphicsWidget *parent)
    : DcpWidget(parent),
      applet(applet),
      watcher(0)
{
    initWidget();
}

QString InternetWidget::title() const
{
    return qtTrId("qtn_conn_ic");
}

InternetWidget::~InternetWidget()
{
}

void InternetWidget::disconnected(const InternetAccessPoint &iap)
{
    if (!iap.isValid() || iap == accessPoint) {
        accessPoint = InternetAccessPoint();
        connectButton->setText(qtTrId("qtn_conn_connect"));
    }
}

void InternetWidget::openKnownNetworks()
{
    emit changeWidget(InternetApplet::KnownNetworksPage);
}

void InternetWidget::openCreateNewConnection()
{
#ifndef NON_MATCHING
    applet->newConnectionWindow()->appear(MSceneWindow::DestroyWhenDone);
#else
    SimpleSheet *sheet = applet->newConnectionWindow();
    if (sheet) {
        sheet->appear(MSceneWindow::DestroyWhenDone);
    }
#endif
}

void InternetWidget::changeToManualDialogFinished(int result)
{
    if (accessPoint.isValid() && result == M::OkButton) {
        accessPoint.setProperty("autoconnect", false);
        accessPoint.disconnect();
    }
}

void InternetWidget::openSelectConnectionDialog()
{
    QDBusInterface icd("com.nokia.icd", "/com/nokia/icd", "com.nokia.icd", QDBusConnection::systemBus());
    icd.call("activate", "");
    QDBusInterface icd2(ICD_DBUS_API_INTERFACE, ICD_DBUS_API_PATH, ICD_DBUS_API_INTERFACE,
                        QDBusConnection::systemBus());
    icd2.call(ICD_DBUS_API_SELECT_REQ, (uint)ICD_CONNECTION_FLAG_UI_EVENT);
}

void InternetWidget::openDataCounters()
{
    emit changeWidget(InternetApplet::DataCounterPage);
}

}
