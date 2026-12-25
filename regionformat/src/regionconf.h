#ifndef REGIONCONF_H
#define REGIONCONF_H

#include <QMap>
#include <QPair>
#include <QString>
#include <QVector>

//! Gets each line of the configuration, returns false to stop.
class FuncBase    // sizeof 0x4
{
public:
    virtual ~FuncBase() {}
    virtual bool operator()(QString &textId, QString &code) = 0;
};

//! Collects all regions.
class ListFillerFunc : public FuncBase    // sizeof 0x8
{
public:
    virtual bool operator()(QString &textId, QString &code);
    QMap<QString, QString> regions() const { return m_regions; }

private:
    QMap<QString, QString> m_regions;   // 0x4, translated name to code
};

//! Finds the name of one region.
class FinderFunc : public FuncBase    // sizeof 0xc
{
public:
    explicit FinderFunc(const QString &code) : m_code(code) {}
    virtual bool operator()(QString &textId, QString &code);
    QString name() const { return m_name; }

private:
    QString m_name;     // 0x4
    QString m_code;     // 0x8
};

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
