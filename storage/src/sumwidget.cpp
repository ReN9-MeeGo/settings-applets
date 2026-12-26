#include "sumwidget.h"
#include "storagedata.h"
#include "stringie.h"
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>
#include <QLinkedList>

class SumWidget::Private    // sizeof 0x20
{
public:
    Private() : total(0) {}

    QLinkedList<StorageData *> storages;    // 0x0
    quint64 total;                          // 0x8
    QGraphicsLinearLayout *layout;          // 0x10
    MLabel *title;                          // 0x14
    MLabel *size;                           // 0x18
};

SumWidget::SumWidget(QGraphicsItem *parent) :
    MStylableWidget(parent),
    d(0)
{
    d = new Private;
    d->layout = new QGraphicsLinearLayout(Qt::Vertical);
    d->layout->setContentsMargins(0, 0, 0, 0);
    d->layout->setSpacing(0);

    MSeparator *spacer = new MSeparator;
    spacer->setStyleName("CommonLargeSpacer");

    d->title = new MLabel(qtTrId("qtn_memu_totalstorage"));
    d->title->setStyleName("CommonTitleInverted");
    d->size = new MLabel;
    d->size->setStyleName("CommonSubTitleInverted");
    d->size->setObjectName("TotalStorage");

    d->layout->addItem(d->title);
    d->layout->addItem(d->size);
    d->layout->addItem(spacer);
    setLayout(d->layout);

    connect(this, SIGNAL(displayEntered()), this, SLOT(updateContent()));
}

void SumWidget::enterDisplayEvent()
{
    updateContent();
    MStylableWidget::enterDisplayEvent();
}

void SumWidget::updateContent()
{
    d->total = 0;
    for (QLinkedList<StorageData *>::iterator it = d->storages.begin(); it != d->storages.end(); ++it) {
        (*it)->updateUsage();
        d->total += (*it)->totalAvailableSpace();
    }
    d->size->setText(Stringie::totals(d->total));
}

SumWidget::~SumWidget()
{
    if (d) {
        delete d;
        d = 0;
    }
}

void SumWidget::addStorageWidget(StorageData *data)
{
    d->storages.append(data);
}

void SumWidget::removeStorageWidget(StorageData *data)
{
    d->storages.removeAll(data);
}
