#ifndef STORAGEAPPLETUTILS_H
#define STORAGEAPPLETUTILS_H

#include <QStringList>

class StorageAppletUtils
{
public:
    //! Directories that hold the data of applications, each ends with "/" or "."
    static QStringList dataContainerList();
    static void getStorageUsage(const QString &path, quint64 &total, quint64 &used);
};

#endif
