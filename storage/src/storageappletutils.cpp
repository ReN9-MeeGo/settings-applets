#include "storageappletutils.h"
#include <QDesktopServices>
#include <sys/vfs.h>

static const QString homeDir("/home/user/");

QStringList StorageAppletUtils::dataContainerList()
{
    static QStringList containers;
    if (containers.isEmpty()) {
        QString hidden = homeDir + ".";
        containers.append(hidden);
        QString data = QDesktopServices::storageLocation(QDesktopServices::DataLocation);
        containers.append(data);
        QString cache = QDesktopServices::storageLocation(QDesktopServices::CacheLocation);
        containers.append(cache);
        QString config = homeDir + ".config/";
        containers.append(config);
    }
    return containers;
}

void StorageAppletUtils::getStorageUsage(const QString &path, quint64 &total, quint64 &used)
{
    struct statfs fs;
#ifndef NON_MATCHING
    statfs(path.toLocal8Bit().constData(), &fs);
    if (fs.f_bsize % 1024 == 0) {
        total = fs.f_bsize * (quint64)fs.f_blocks;
        used = total - (quint64)fs.f_bavail * fs.f_bsize;
    } else {
        throw "please panic here";
    }
#else
    total = used = 0;
    if (statfs(path.toLocal8Bit().constData(), &fs) != 0)
        return;
    total = fs.f_bsize * (quint64)fs.f_blocks;
    used = total - (quint64)fs.f_bavail * fs.f_bsize;
#endif
}
