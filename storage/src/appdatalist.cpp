#include "appdatalist.h"
#include "appdatalistentry.h"
#include "appdatalistmodel.h"
#include "listitem.h"
#include "stringie.h"
#include <MAbstractCellCreator>
#include <MWidgetRecycler>

class AppDataList::CellCreator : public MCellCreator    // sizeof 0x10
{
public:
    explicit CellCreator(AppDataList *list);

    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;
    virtual QSizeF cellSize() const;

private:
    QSizeF size;            // 0x4
    AppDataList *list;      // 0xc
};

class AppDataList::Private  // sizeof 0x4
{
public:
    explicit Private(Model *model) : model(model) {}

    Model *model;
};

MWidget *AppDataList::CellCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    ListItem *item = qobject_cast<ListItem *>(recycler.take(ListItem::staticMetaObject.className()));
    if (!item) {
        item = new ListItem("foo", "bar", list);
        item->setStyleName("CommonLargePanelInverted");
    }
    updateCell(index, item);
    return item;
}

void AppDataList::CellCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    ListItem *item = qobject_cast<ListItem *>(cell);
    if (item) {
        Entry *entry = static_cast<Entry *>(index.data().value<void *>());
        item->setTitle(entry->name());
        item->setSubtitle(Stringie::sizeString(entry->size()));
        item->setImage(entry->icon());
    }
}

AppDataList::AppDataList(Model *model, QGraphicsItem *parent) :
    MList(parent),
    d(new Private(model))
{
    setItemModel(model);
    setCellCreator(new CellCreator(this));
}

AppDataList::CellCreator::CellCreator(AppDataList *list) :
    list(list)
{
    ListItem item("foo", "bar");
    size = item.sizeHint(Qt::PreferredSize);
}

AppDataList::~AppDataList()
{
    if (d) {
        delete d;
        d = 0;
    }
}

QSizeF AppDataList::CellCreator::cellSize() const
{
    return size;
}
