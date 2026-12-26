#ifndef REGIONCONFREADER_H
#define REGIONCONFREADER_H

#include <QStringList>

//! Reads the codes of the regions that the system supports.
class RegionConfReader
{
public:
    QStringList availableRegions();
};

#endif
