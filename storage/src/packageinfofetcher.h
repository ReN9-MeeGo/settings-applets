#ifndef PACKAGEINFOFETCHER_H
#define PACKAGEINFOFETCHER_H

// Draft by hand from the exported names. "?" marks a return type that is not known yet.

#include "appdatalist.h"
#include <QObject>
#include <QStringList>

class AppDataList::PackageInfoFetcher : public QObject
{
    Q_OBJECT

public:
    explicit PackageInfoFetcher(QObject *parent = 0);

    void fetchInfo(const QString &);        // ?
    void getPackageEntry() const;           // ?

signals:
    void infoFilled();

private slots:
    void openListFile();
    void parseDesktopFiles();
    void countStorageUse();

private:
    void crawlForDiskUsage(const char *);   // ?

    QString member_8;           // 0x8, all member names are unknown
    QString member_c;           // 0xc
    void *unknown_10[2];        // 0x10
    QString member_18;          // 0x18
    QStringList member_1c;      // 0x1c
};

#endif
