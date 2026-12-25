#include "storagewidget.h"
#include "storagedata.h"
#include <MLabel>
#include <QGraphicsGridLayout>

class StorageWidget::Private    // sizeof 0x8
{
public:
    MLabel *label;          // 0x0
    StorageData *data;      // 0x4
};

StorageWidget::StorageWidget(const char *path, QString title, QGraphicsItem *parent) :
    MStylableWidget(parent),
    d(0)
{
    d = new Private;
    d->label = new MLabel(title);
    d->label->setStyleName("CommonTitleInverted");
    d->data = new StorageData(path, this);

    QGraphicsGridLayout *layout = d->data->storageLayout();
    layout->addItem(d->label, 0, 0);
    setStyleName("CommonLargePanelInverted");
    setLayout(layout);
}

StorageWidget::~StorageWidget()
{
    if (d) {
        delete d;
        d = 0;
    }
}

StorageData *StorageWidget::storageData() const
{
    return d->data;
}
