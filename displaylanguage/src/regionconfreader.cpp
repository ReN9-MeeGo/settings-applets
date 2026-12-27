#include "regionconfreader.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>

static const QString oldConfigFile("/etc/meego-supported-regions.conf");
static const QString configFile("/usr/share/meegotouch/locationdatabase/meego-supported-regions.conf");

QStringList RegionConfReader::availableRegions()
{
    QFile file(configFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        file.setFileName(oldConfigFile);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "unable to open " << oldConfigFile << ": " << file.errorString();
            return QStringList();
        }
    }

    QStringList regions;
    QTextStream stream(&file);
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split(" ", QString::SkipEmptyParts);
#ifndef NON_MATCHING
        regions.append(fields[1]);
#else
        if (fields.size() > 1)
            regions.append(fields[1]);
#endif
    }
    return regions;
}
