#include "mainwidget.h"
#include "activestoragewidget.h"
#include "storagedata.h"
#include "storagewidget.h"
#include "sumwidget.h"
#include <MLabel>
#include <QGraphicsLinearLayout>
#include <qmusbmode.h>

MainWidget::MainWidget(QGraphicsWidget *parent) :
    DcpWidget(parent)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);

    MLabel *header = new MLabel(qtTrId("qtn_memu_appname"));
    header->setStyleName("CommonHeaderInverted");

    sum = new SumWidget;
    sum->setStyleName("CommonTextFrameInverted");
    layout->addItem(header);
    layout->addItem(sum);

    ActiveStorageWidget *apps = new ActiveStorageWidget("/", qtTrId("qtn_memu_apps"));
    apps->setObjectName("InstalledApps");
    connect(apps, SIGNAL(clicked()), this, SLOT(invokePkgDamager()));
    layout->addItem(apps);
    sum->addStorageWidget(apps->storageData());

    ActiveStorageWidget *appsData = new ActiveStorageWidget("/home", qtTrId("qtn_memu_appdata"));
    appsData->setObjectName("AppsData");
    connect(appsData, SIGNAL(clicked()), this, SLOT(displayAppDataPage()));
    layout->addItem(appsData);
    sum->addStorageWidget(appsData->storageData());

    StorageWidget *user = new StorageWidget("/home/user/MyDocs", qtTrId("qtn_memu_userdata"));
    user->setObjectName("UserData");
    layout->addItem(user);
    sum->addStorageWidget(user->storageData());
    userData = user->storageData();

    layout->addStretch();
    sum->updateContent();
    setLayout(layout);

    MeeGo::QmUSBMode *usbMode = new MeeGo::QmUSBMode(this);
    connect(usbMode, SIGNAL(modeChanged(MeeGo::QmUSBMode::Mode)), this, SLOT(usbModeChanged()));
}

void MainWidget::invokePkgDamager()
{
    activatePluginByName("Manage applications");
}

MainWidget::~MainWidget()
{
}

void MainWidget::usbModeChanged()
{
    userData->updateUsage();
}

void MainWidget::displayAppDataPage()
{
    changeWidget(1);
}

void MainWidget::displayLuserDataPage()
{
    changeWidget(2);
}
