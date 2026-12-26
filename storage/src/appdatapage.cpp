#include "appdatapage.h"
#include "appdatalistmodel.h"
#include "storagedata.h"
#include <MLabel>
#include <MStylableWidget>
#include <QGraphicsGridLayout>
#include <QGraphicsLinearLayout>

class AppDataPage::Private  // sizeof 0xc
{
public:
    QGraphicsLinearLayout *layout;  // 0x0
    AppDataList *list;              // 0x4
    StorageData *data;              // 0x8
};

AppDataPage::AppDataPage(AppDataList::Model *model, QGraphicsWidget *parent) :
    DcpWidget(parent),
    d(new Private)
{
    d->layout = new QGraphicsLinearLayout(Qt::Vertical);
    setLayout(d->layout);
    d->layout->setContentsMargins(0, 0, 0, 0);

    MLabel *header = new MLabel(qtTrId("qtn_memu_appdata"));
    header->setStyleName("CommonHeaderInverted");

    d->data = new StorageData("/home", this);
    d->data->setObjectName("AppDataPageStorageWidget");
    d->data->sizeLabel()->setStyleName("CommonTitleInverted");

    MStylableWidget *panel = new MStylableWidget;
    panel->setStyleName("CommonLargePanelInverted");
    panel->setLayout(d->data->storageLayout());

    d->list = new AppDataList(model);

    d->layout->addItem(header);
    d->layout->addItem(panel);
    d->layout->addItem(d->list);
    d->layout->addStretch();
}

AppDataPage::~AppDataPage()
{
    if (d) {
        delete d;
        d = 0;
    }
}
