#include "regionconf.h"
#include <QFile>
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

bool FinderFunc::operator()(QString &textId, QString &code)
{
    if (code == m_code) {
        m_name = translate(textId);
        return false;
    }
    return true;
}

bool ListFillerFunc::operator()(QString &textId, QString &code)
{
    m_regions.insert(translate(textId), code);
    return true;
}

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
        if (!func(fields[0], fields[1])) {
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
