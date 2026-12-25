#ifndef STORAGEAPPLETUTILS_H
#define STORAGEAPPLETUTILS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>

class StorageAppletUtils
{

public:
    void dataContainerList();    // ?
    void getStorageUsage(const QString &, unsigned long long &, unsigned long long &);    // ?

private:
    // members: see notes
};

#endif
