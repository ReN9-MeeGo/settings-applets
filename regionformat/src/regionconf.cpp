#include "regionconf.h"
#include <QFile>
#include <QMap>
#include <QMapIterator>
#include <QStringList>
#include <QTextStream>

// A struct, so that gcc loads the pointers instead of folding them
static const struct {
    const char *path;
    const char *oldPath;
} configFile = {
    "/usr/share/meegotouch/locationdatabase/meego-supported-regions.conf",
    "/etc/meego-supported-regions.conf"
};

// The translations hold variants of different length, separated by U+009C
static QString translate(const QString &textId)
{
    return qtTrId(textId.toAscii().data()).split(QChar(0x9c)).last();
}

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
    virtual bool operator()(QString &textId, QString &code)
    {
        m_regions.insert(translate(textId), code);
        return true;
    }
    QMap<QString, QString> regions() const { return m_regions; }

private:
    QMap<QString, QString> m_regions;   // 0x4, translated name to code
};

//! Finds the name of one region.
class FinderFunc : public FuncBase    // sizeof 0xc
{
public:
    explicit FinderFunc(const QString &code) : m_code(code) {}
    virtual bool operator()(QString &textId, QString &code)
    {
        if (code == m_code) {
            m_name = translate(textId);
            return false;
        }
        return true;
    }
    QString name() const { return m_name; }

private:
    QString m_name;     // 0x4
    QString m_code;     // 0x8
};

QVector<QPair<QString, QString> > RegionConf::getAvailableRegions()
{
    if (regions.isEmpty()) {
        fillRegionList();
    }
    return regions;
}

void RegionConf::fillRegionList()
{
    ListFillerFunc filler;
    readRegionConfig(filler);

    QMapIterator<QString, QString> it(filler.regions());
    while (it.hasNext()) {
        it.next();
        regions.append(qMakePair(it.key(), it.value()));
    }
}

QString RegionConf::fastRegionName(const QString &code)
{
    if (regions.isEmpty()) {
        FinderFunc finder(code);
        readRegionConfig(finder);
        return finder.name();
    }
    return QString();
}

void RegionConf::readRegionConfig(FuncBase &func)
{
    QFile file(configFile.path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        file.setFileName(configFile.oldPath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        }
    }

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split(" ", QString::SkipEmptyParts);
#ifndef NON_MATCHING
        if (!func(fields[0], fields[1])) {
#else
        if (fields.size() > 1 && !func(fields[0], fields[1])) {
#endif
            break;
        }
    }
    file.close();
}

RegionConf::~RegionConf()
{
}

RegionConf::RegionConf()
{
}
