#ifndef APPDATALIST_H
#define APPDATALIST_H

#include <MList>

//! List of the applications with the size of their data.
class AppDataList : public MList    // sizeof 0x20
{
public:
    class Model;
    class Entry;
    class PackageInfoFetcher;

    explicit AppDataList(Model *model, QGraphicsItem *parent = 0);
    virtual ~AppDataList();

private:
    class CellCreator;
    class Private;
    Private *d;     // 0x1c
};

#endif
