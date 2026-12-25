#include "regionconf.h"
#include <QFile>
#include <QMapIterator>
#include <QStringList>
#include <QTextStream>

static const char *const configFile = "/usr/share/meegotouch/locationdatabase/meego-supported-regions.conf";
static const char *const oldConfigFile = "/etc/meego-supported-regions.conf";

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

FuncBase::~FuncBase()
{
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
    if (!regions.isEmpty()) {
        return QString();
    }
    FinderFunc finder(code);
    readRegionConfig(finder);
    return finder.name();
}

void RegionConf::readRegionConfig(FuncBase &func)
{
    QFile file(configFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        file.setFileName(oldConfigFile);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        }
    }

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split(" ");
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
