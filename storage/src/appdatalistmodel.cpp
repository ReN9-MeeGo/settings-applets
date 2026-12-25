#include "appdatalistmodel.h"
#include "appdatalistentry.h"
#include "packageinfofetcher.h"
#include "storageappletutils.h"
#include <QDir>
#include <QSet>
#include <QVariant>

class AppDataList::Model::Private   // sizeof 0x38
{
public:
    Private() : total(0) {}

    void populateEntries();
    void enqueue();

    QList<Entry *> entries;         // 0x0
    PackageInfoFetcher fetcher;     // 0x8
    QString package;                // 0x28, the one that is fetched now
    QList<QString> pending;         // 0x2c
    quint64 total;                  // 0x30, size of all entries
};

AppDataList::Model::Model(QObject *parent) :
    MAbstractItemModel(parent),
    d(0)
{
    d = new Private;
    d->populateEntries();
    connect(&d->fetcher, SIGNAL(infoFilled()), this, SLOT(addToModel()));
}

// Every directory in the data containers can belong to a package of that name
void AppDataList::Model::Private::populateEntries()
{
    QStringList containers = StorageAppletUtils::dataContainerList();
    QSet<QString> names;
    foreach (QString container, containers) {
        QDir dir(container);
        QFileInfoList infos = dir.entryInfoList(QDir::Dirs | QDir::NoSymLinks | QDir::Hidden | QDir::NoDotAndDotDot);
        for (QFileInfoList::iterator it = infos.begin(); it != infos.end(); ++it) {
            QString name = it->fileName();
            if (name.startsWith(".")) {
                name.remove(0, 1);
            }
            names.insert(name);
        }
    }
    pending = names.toList();
    enqueue();
}

void AppDataList::Model::addToModel()
{
    Entry *entry = d->fetcher.getPackageEntry();
    if (entry) {
        if (!entry->name().isEmpty()) {
            int row = 0;
            for (; row < d->entries.count(); row++) {
                if (d->entries[row]->size() < entry->size()) {
                    break;
                }
            }
            d->total += entry->size();
            beginInsertRows(QModelIndex(), row, row, true);
            d->entries.insert(row, entry);
            endInsertRows();
        } else {
            delete entry;
        }

        if (d->pending.isEmpty()) {
            quint64 used = 0;
            quint64 total = 0;
            StorageAppletUtils::getStorageUsage("/home/", total, used);
            Entry *others = new Entry(qtTrId("qtn_memu_details_otherinstalls"), used - d->total,
                                      "icon-m-content-application");
            int row = d->entries.count();
            beginInsertRows(QModelIndex(), row, row, true);
            d->entries.insert(row, others);
            endInsertRows();
        }
    }
    d->enqueue();
}

AppDataList::Model::~Model()
{
    if (d) {
        foreach (Entry *entry, d->entries) {
            delete entry;
        }
        d->entries.clear();
        delete d;
        d = 0;
    }
}

void AppDataList::Model::Private::enqueue()
{
    if (pending.isEmpty()) {
        package.clear();
    } else {
        package = pending.takeFirst();
        fetcher.fetchInfo(package);
    }
}

QVariant AppDataList::Model::itemData(int row, int, int) const
{
    return QVariant::fromValue<void *>(d->entries[row]);
}

QString AppDataList::Model::groupTitle(int) const
{
    return "ho ho ho";
}

int AppDataList::Model::groupCount() const
{
    return 1;
}

int AppDataList::Model::rowCountInGroup(int group) const
{
    if (group == -1 || group == 0) {
        return d->entries.count();
    }
    return 0;
}
