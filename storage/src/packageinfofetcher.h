#ifndef PACKAGEINFOFETCHER_H
#define PACKAGEINFOFETCHER_H

#include "appdatalist.h"
#include <QObject>
#include <QStringList>

//! Finds the name, the icon and the data size of a package, one step per event loop run.
class AppDataList::PackageInfoFetcher : public QObject  // sizeof 0x20
{
    Q_OBJECT

public:
    explicit PackageInfoFetcher(QObject *parent = 0);

    void fetchInfo(const QString &package);
    //! New entry with the result, 0 if there is no package
    Entry *getPackageEntry() const;

signals:
    void infoFilled();

private slots:
    void openListFile();
    void parseDesktopFiles();
    void countStorageUse();

private:
    quint64 crawlForDiskUsage(const char *path);

    QString package;            // 0x8
    QString name;               // 0xc
    quint64 size;               // 0x10
    QString icon;               // 0x18
    QStringList desktopFiles;   // 0x1c
};

#endif
