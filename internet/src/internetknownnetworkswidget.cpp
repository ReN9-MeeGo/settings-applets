#include "internetknownnetworkswidget.h"
#include "changetomanualdialog.h"
#include "connectionlist.h"
#include "connectionmodel.h"
#include "connectionprocess.h"
#include "dialoghelperwidget.h"
#include "internetapplet.h"
#include "scanresult.h"
#include <MHelpButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

InternetKnownNetworksWidget::~InternetKnownNetworksWidget()
{
}

QString InternetKnownNetworksWidget::title() const
{
    return qtTrId("qtn_conn_known_networks");
}

void InternetKnownNetworksWidget::initWidget()
{
    model = new ConnectionModel(this);
    model->setSavedConnectionsMode();

    list = new ConnectionList;
    list->setShowGroups(true);
    list->setConnectActionEnabled(true);
    list->setClearModelOnEnterDisplayEvent(false);
    list->setEditActionEnabled(false);
    list->setForgetActionEnabled(true);
    list->setConnectionModel(model);
    list->setHeaderSuppressionEnabled(true);
    list->setShowDrillDownIcon(true);

    MWidget *content = new MWidget;

    MLabel *titleLabel = new MLabel(qtTrId("qtn_conn_known_networks"));
    titleLabel->setStyleName("CommonHeader");

    MWidget *header = new MWidget;
    QGraphicsLinearLayout *headerLayout = new QGraphicsLinearLayout(Qt::Horizontal);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(0);
    MHelpButton *helpButton = new MHelpButton("CTX_IDUG_MEEGO_CONN_NETWORK.html");
    helpButton->setViewType(MButton::iconType);
    helpButton->setIconID("icon-s-description-inverse");
    helpButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    headerLayout->addItem(titleLabel);
    headerLayout->setAlignment(titleLabel, Qt::AlignLeft);
    headerLayout->addStretch();
    headerLayout->addItem(helpButton);
    headerLayout->setAlignment(helpButton, Qt::AlignRight | Qt::AlignVCenter);
    header->setLayout(headerLayout);

    MLayout *contentLayout = new MLayout;
    contentLayout->setContentsMargins(0, 0, 0, 0);
    content->setLayout(contentLayout);

    listPolicy = new MLinearLayoutPolicy(contentLayout, Qt::Vertical);
    listPolicy->addItem(header);
    listPolicy->addItem(list);
    listPolicy->addStretch();

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonHeaderDivider");
    MWidgetController *panel = new MWidgetController;
    panel->setStyleName("CommonPanel");
    MLabel *emptyLabel = new MLabel(qtTrId("qtn_conn_no_known_exists"));
    emptyLabel->setStyleName("CommonSingleTitleInverted");
    QGraphicsLinearLayout *panelLayout = new QGraphicsLinearLayout(Qt::Horizontal, panel);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    panelLayout->setSpacing(0);
    panelLayout->addItem(emptyLabel);
    panelLayout->setAlignment(emptyLabel, Qt::AlignVCenter);

    emptyPolicy = new MLinearLayoutPolicy(contentLayout, Qt::Vertical);
    emptyPolicy->addItem(header);
    emptyPolicy->addItem(separator);
    emptyPolicy->addItem(panel);
    emptyPolicy->addStretch();

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(new DialogHelperWidget(content));

    connect(list, SIGNAL(internetAccessPointSelected()), this, SLOT(internetAccessPointSelected()));
    connect(list, SIGNAL(internetAccessPointConnectSelected()), this, SLOT(internetAccessPointConnectSelected()));
    connect(list, SIGNAL(internetAccessPointDisconnectSelected()),
            this, SLOT(internetAccessPointDisconnectSelected()));
    connect(model, SIGNAL(rowsInserted(QModelIndex,int,int)), this, SLOT(modelUpdated()));
    connect(model, SIGNAL(rowsRemoved(QModelIndex,int,int)), this, SLOT(modelUpdated()));
    modelUpdated();
}

void InternetKnownNetworksWidget::modelUpdated()
{
    if (model->rowCount() <= 0) {
        emptyPolicy->activate();
    } else {
        listPolicy->activate();
    }
}

void InternetKnownNetworksWidget::internetAccessPointSelected()
{
    QList<InternetAccessPoint> selected = list->selectedInternetAccessPoints();
    if (selected.count() > 0) {
        accessPoint = selected[0];
        if (accessPoint.property("readonly").toBool()) {
            return;
        }
        applet->launchEditor(accessPoint.id());
    }
}

InternetKnownNetworksWidget::InternetKnownNetworksWidget(InternetApplet *applet, QGraphicsWidget *parent)
    : DcpWidget(parent),
      applet(applet),
      model(0),
      list(0),
      connectionProcess(applet->findChild<ConnectionProcess *>()),
      listPolicy(0),
      emptyPolicy(0)
{
    initWidget();
}

void InternetKnownNetworksWidget::internetAccessPointConnectSelected()
{
    QList<InternetAccessPoint> selected = list->selectedInternetAccessPoints();
    if (selected.count() < 1) {
        return;
    }
    if (connectionProcess) {
        connectionProcess->deleteLater();
        connectionProcess = 0;
    }
    connectionProcess = new ConnectionProcess(selected, applet);
    connect(connectionProcess, SIGNAL(error(QString)), this, SLOT(connectionError(QString)));
    connectionProcess->start();
}

void InternetKnownNetworksWidget::internetAccessPointDisconnectSelected()
{
    QList<InternetAccessPoint> selected = list->selectedInternetAccessPoints();
    if (selected.count() < 1) {
        return;
    }
    if (connectionProcess) {
        connectionProcess->deleteLater();
        connectionProcess = 0;
    }
    foreach (InternetAccessPoint iap, selected) {
        if (iap.isAutoConnect()) {
            ChangeToManualDialog *dialog = new ChangeToManualDialog;
            connect(dialog, SIGNAL(finished(int)), this, SLOT(changeToManualDialogFinished(int)));
            dialog->appear(MSceneWindow::DestroyWhenDone);
        } else {
            iap.disconnect();
        }
    }
}

void InternetKnownNetworksWidget::connectionError(const QString &error)
{
    qWarning("Unable to connect IAP: %s", error.toUtf8().constData());
    connectionProcess->deleteLater();
    connectionProcess = 0;
}

void InternetKnownNetworksWidget::editorStartedConnecting()
{
    ScanResult scanResult(accessPoint);
    model->setActiveConnection(scanResult, accessPoint);
}

InternetAccessPoint InternetKnownNetworksWidget::selectedInternetAccessPoint() const
{
    return accessPoint;
}

void InternetKnownNetworksWidget::changeToManualDialogFinished(int result)
{
    QList<InternetAccessPoint> selected = list->selectedInternetAccessPoints();
    if (selected.count() < 1) {
        return;
    }
    InternetAccessPoint iap = selected[0];
    if (result == M::OkButton) {
        iap.setProperty("autoconnect", false);
        iap.disconnect();
    }
}

}
