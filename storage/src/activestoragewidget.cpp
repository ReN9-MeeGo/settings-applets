#include "activestoragewidget.h"
#include "storagedata.h"
#include <MImageWidget>
#include <MLabel>
#include <QGraphicsGridLayout>

class ActiveStorageWidget::Private  // sizeof 0xc
{
public:
    QString title;          // 0x0
    MLabel *label;          // 0x4
    StorageData *data;      // 0x8
};

ActiveStorageWidget::ActiveStorageWidget(const char *path, QString title, QGraphicsItem *parent) :
    MBasicListItem(MBasicListItem::SingleTitle, parent),
    d(0)
{
    d = new Private;
    d->data = new StorageData(path, this);
    d->title = title;
    setStyleName("CommonLargePanelInverted");
}

QGraphicsLayout *ActiveStorageWidget::createLayout()
{
    d->label = new MLabel(d->title);
    d->label->setStyleName("CommonTitleInverted");

    QGraphicsGridLayout *layout = d->data->storageLayout();
    layout->addItem(d->label, 0, 0);

    MImageWidget *arrow = new MImageWidget("icon-m-common-drilldown-arrow-inverse");
    arrow->setStyleName("CommonDrillDownIcon");
    layout->addItem(arrow, 0, 1, 2, 1);
    layout->setAlignment(arrow, Qt::AlignCenter);
    return layout;
}

ActiveStorageWidget::~ActiveStorageWidget()
{
    if (d) {
        delete d;
        d = 0;
    }
}

StorageData *ActiveStorageWidget::storageData() const
{
    return d->data;
}
