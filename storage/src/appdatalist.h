#ifndef APPDATALIST_H
#define APPDATALIST_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MList>

class QGraphicsItem;

class AppDataList : public MList    // sizeof 0x20
{

public:
    class Model;
    class Entry;
    class PackageInfoFetcher;

    AppDataList(AppDataList::Model *, QGraphicsItem *);
    virtual ~AppDataList();

private:
    // members: see notes
};

#endif
