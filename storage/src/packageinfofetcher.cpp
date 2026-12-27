#include "packageinfofetcher.h"
#include "appdatalistentry.h"
#include "charbufutils.h"
#include "storageappletutils.h"
#include <MDesktopEntry>
#include <QFile>
#include <QLinkedList>
#include <QTextStream>
#include <QTimer>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

static const QString listSuffix(".list");
static const QString desktopSuffix(".desktop");
static const QString packageInfoDir("/var/lib/dpkg/info/");
static const QString applicationsDir("/usr/share/applications/");

void AppDataList::PackageInfoFetcher::parseDesktopFiles()
{
    if (desktopFiles.isEmpty()) {
        emit infoFilled();
        return;
    }

    while (!desktopFiles.isEmpty()) {
        QString file = desktopFiles.takeFirst();
        MDesktopEntry entry(file);
        if (!entry.isValid()) {
            continue;
        }
        if (entry.type() != QString("Application")) {
            continue;
        }
        if (entry.notShowIn().contains("X-MeeGo")) {
            continue;
        }
        if (!entry.onlyShowIn().isEmpty() && !entry.onlyShowIn().contains("X-MeeGo")) {
            continue;
        }
        name = entry.name();
        icon = entry.icon();
        break;
    }
    QTimer::singleShot(0, this, SLOT(countStorageUse()));
}

void AppDataList::PackageInfoFetcher::fetchInfo(const QString &package)
{
    this->package = package;
    name.clear();
    size = 0;
    icon.clear();
    desktopFiles.clear();
    QTimer::singleShot(0, this, SLOT(openListFile()));
}

void AppDataList::PackageInfoFetcher::openListFile()
{
    QString listFile = packageInfoDir + package + listSuffix;
    QFile file(listFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit infoFilled();
        return;
    }

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        if (line.startsWith(applicationsDir) && line.endsWith(desktopSuffix)) {
            desktopFiles.append(line);
        }
    }
    QTimer::singleShot(0, this, SLOT(parseDesktopFiles()));
}

void AppDataList::PackageInfoFetcher::countStorageUse()
{
    if (name.isEmpty()) {
        emit infoFilled();
        return;
    }

    QStringList containers = StorageAppletUtils::dataContainerList();
    foreach (QString container, containers) {
        QString path = container + package;
        size += crawlForDiskUsage(path.toLocal8Bit().constData());
    }
    emit infoFilled();
}

quint64 AppDataList::PackageInfoFetcher::crawlForDiskUsage(const char *path)
{
    quint64 total = 0;
    QLinkedList<char *> dirs;
    struct stat st;

    int length = strlen(path);
    char *first = new char[length + 1];
    memcpy(first, path, length);
    first[length] = 0;
    dirs.push_back(first);

    while (!dirs.isEmpty()) {
        char *dir = dirs.takeFirst();
        DIR *handle = opendir(dir);
        if (!handle) {
            delete[] dir;
            continue;
        }

        char *file = new char[strlen(dir) + 256 + 2];
        memcpy(file, dir, strlen(dir));
        char *name = file + strlen(dir);
        *name++ = '/';

        for (struct dirent *entry = readdir(handle); entry; entry = readdir(handle)) {
            if (entry->d_type == DT_DIR
#ifndef NON_MATCHING
                    && !(entry->d_name[0] == '.' && (entry->d_name[1] == 0 || entry->d_name[1] == '.'))) {
#else
                    && !(entry->d_name[0] == '.' && (entry->d_name[1] == 0 || (entry->d_name[1] == '.' && entry->d_name[2] == 0)))) {
#endif
                char *child = charbufutils::appendPath(dir, entry->d_name);
                dirs.push_back(child);
                if (stat(child, &st) == 0) {
                    total += st.st_size;
                }
            } else if (entry->d_type == DT_REG) {
                size_t nameLength = strlen(entry->d_name);
                bool tooLong = nameLength > 256;
                char *child;
                if (tooLong) {
                    child = charbufutils::appendPath(dir, entry->d_name);
                } else {
                    memcpy(name, entry->d_name, nameLength + 1);
                    child = file;
                }
                if (stat(child, &st) == 0) {
                    total += st.st_size;
                }
                if (tooLong) {
#ifndef NON_MATCHING
                    delete child;
#else
                    delete[] child;
#endif
                }
            }
        }
        delete[] dir;
        delete[] file;
        closedir(handle);
    }
    return total;
}

AppDataList::PackageInfoFetcher::PackageInfoFetcher(QObject *parent) :
    QObject(parent),
    size(0)
{
}

AppDataList::Entry *AppDataList::PackageInfoFetcher::getPackageEntry() const
{
    if (package.isEmpty()) {
        return 0;
    }
    return new Entry(name, size, icon);
}
