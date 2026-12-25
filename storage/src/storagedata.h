#ifndef STORAGEDATA_H
#define STORAGEDATA_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

class StorageData : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    StorageData(const char *, QObject *);
    virtual ~StorageData();

public slots:
    void updateUsage();

public:
    void updateUsageInfo();    // ?
    void totalAvailableSpace();    // ?
    void progressIndicator() const;    // ?
    void sizeLabel() const;    // ?
    void storageLayout() const;    // ?

private:
    // members: see notes
};

#endif
