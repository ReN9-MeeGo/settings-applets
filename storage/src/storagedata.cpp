#include "storagedata.h"
#include "storageappletutils.h"
#include "stringie.h"
#include <MLabel>
#include <MProgressIndicator>
#include <QFile>
#include <QGraphicsGridLayout>
#include <QStringList>

class StorageData::Private  // sizeof 0x28
{
public:
    bool isMounted();
    quint64 getTotalSpaceForUnmountedFs();

    MLabel *sizeLabel;                  // 0x0
    MProgressIndicator *progress;       // 0x4
    QGraphicsGridLayout *layout;        // 0x8
    QString path;                       // 0xc
    quint64 unused;                     // 0x10, never set
    quint64 used;                       // 0x18
    quint64 total;                      // 0x20
};

StorageData::StorageData(const char *path, QObject *parent) :
    QObject(parent),
    d(0)
{
    d = new Private;
    d->path = path;

    d->sizeLabel = new MLabel("sizehere");
    d->sizeLabel->setStyleName("CommonSubTitleInverted");
    d->sizeLabel->setObjectName("StorageLabel");

    d->progress = new MProgressIndicator(0, MProgressIndicator::barType);
    d->progress->setStyleName("CommonProgressBarInverted");
    d->progress->setRange(0, 100);
    d->progress->setValue(50);

    d->layout = new QGraphicsGridLayout;
    d->layout->setContentsMargins(0, 0, 0, 0);
    d->layout->setSpacing(0);
    d->layout->addItem(d->sizeLabel, 1, 0);
    d->layout->addItem(d->progress, 2, 0, 1, 2);

    updateUsageInfo();
}

StorageData::~StorageData()
{
    if (d) {
        if (d->layout) {
            delete d->layout;
        }
        delete d;
        d = 0;
    }
}

void StorageData::updateUsage()
{
    updateUsageInfo();
}

void StorageData::updateUsageInfo()
{
    if (d->isMounted()) {
        StorageAppletUtils::getStorageUsage(d->path, d->total, d->used);
#ifndef NON_MATCHING
        d->progress->setValue(d->used / (d->total / 100));
#else
        d->progress->setValue(d->total ? d->used * 100 / d->total : 0);
#endif
        d->sizeLabel->setText(Stringie::usage(d->used, d->total));
    } else {
        d->total = d->getTotalSpaceForUnmountedFs() * 1024;
        d->used = 0;
        d->progress->setValue(0);
        d->sizeLabel->setText(qtTrId("qtn_memu_size_in_msm"));
    }
}

QGraphicsGridLayout *StorageData::storageLayout() const
{
    QGraphicsGridLayout *layout = d->layout;
    d->layout = 0;
    return layout;
}

MLabel *StorageData::sizeLabel() const
{
    return d->sizeLabel;
}

bool StorageData::Private::isMounted()
{
    QFile mounts("/proc/mounts");
    if (!mounts.exists() || !mounts.open(QIODevice::ReadOnly)) {
        return false;
    }

    QByteArray line;
    while ((line = mounts.readLine()).size() > 0) {
        QList<QByteArray> fields = line.split(' ');
        QList<QByteArray>::iterator it = fields.begin();
        if (it == fields.end() || ++it == fields.end()) {
            continue;
        }
        if (path == *it) {
            return true;
        }
    }
    mounts.close();
    return false;
}

quint64 StorageData::Private::getTotalSpaceForUnmountedFs()
{
    QString device;
    QFile fstab("/etc/fstab");
    if (!fstab.exists() || !fstab.open(QIODevice::ReadOnly)) {
        return 0;
    }

    QByteArray line;
    while ((line = fstab.readLine()).size() > 0) {
        QList<QByteArray> fields = line.split(' ');
        QList<QByteArray>::iterator it = fields.begin();
        if (it == fields.end() || ++it == fields.end()) {
            continue;
        }
        if (path == *it) {
            device = fields.first().split('/').last();
            break;
        }
    }
    fstab.close();
    if (device.isEmpty()) {
        return 0;
    }

    QFile partitions("/proc/partitions");
    if (!partitions.exists() || !partitions.open(QIODevice::ReadOnly)) {
        return 0;
    }

    // title and empty line
    partitions.readLine();
    partitions.readLine();
    while ((line = partitions.readLine()).size() > 0) {
        QList<QByteArray> fields = line.split(' ');
        QString size;
        int field = 0;
        for (QList<QByteArray>::iterator it = fields.begin(); it != fields.end(); ++it) {
            if (field == 2 && it->size() != 0) {
                size = *it;
            } else if (field == 3 && it->size() != 0) {
                if (device == it->left(it->size() - 1)) {
                    bool ok = false;
                    quint64 blocks = size.toULongLong(&ok);
                    partitions.close();
                    return ok ? blocks : 0;
                }
            }
            if (it->size() != 0) {
                field++;
            }
        }
    }
    partitions.close();
    return 0;
}

MProgressIndicator *StorageData::progressIndicator() const
{
    return d->progress;
}

quint64 StorageData::totalAvailableSpace()
{
    return d->total;
}
