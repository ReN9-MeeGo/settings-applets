#ifndef REGIONCONF_H
#define REGIONCONF_H

#include <QPair>
#include <QString>
#include <QVector>

class FuncBase;

//! The regions that the system supports, read from the configuration file.
class RegionConf    // sizeof 0x8
{
public:
    RegionConf();
    virtual ~RegionConf();

    //! Translated names and codes
    QVector<QPair<QString, QString> > getAvailableRegions();
    //! Translated name of one region, without filling the list
    QString fastRegionName(const QString &code);

private:
    void fillRegionList();
    void readRegionConfig(FuncBase &func);

    QVector<QPair<QString, QString> > regions;  // 0x4
};

#endif
