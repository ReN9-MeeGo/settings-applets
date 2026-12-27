#include "timezonemodel.h"
#include "settings.h"
#include <MCalendar>
#include <mcountry.h>
#include <MLocaleBuckets>
#include <mlocationdatabase.h>
#include <QDebug>
#include <QMap>
#include <QRegExp>
#include <QSet>
#include <QStringBuilder>
#include <QTimer>
#include <time.h>

//! Keeps the texts for the offsets to GMT.
class GmtCacher    // sizeof 0xc
{
public:
    GmtCacher() :
        locale(MLocale::createSystemMLocale())
    {
        locale->connectSettings();
    }

    ~GmtCacher()
    {
        locale->disconnectSettings();
        delete locale;
    }

    QString toGmt(int offset)
    {
        QString text = gmts[offset];
        if (text.isEmpty()) {
            int minutes = offset / 60000;
            QString timezone;
            timezone.sprintf("GMT%+d:%02d", minutes / 60, qAbs(minutes % 60));
            text = locale->formatDateTimeICU(MCalendar(*locale, timezone), "zzzz");
            gmts[offset] = text;
        }
        return text;
    }

    QString toFilter(int offset)
    {
        QString text = filters[offset];
        if (text.isEmpty()) {
            text = toGmt(offset);
            int digit = text.indexOf(QRegExp("\\d"));
            text = text.mid(digit - 1);
            filters[offset] = text;
        }
        return text;
    }

private:
    MLocale *locale;                    // 0x0
    QHash<int, QString> gmts;           // 0x4
    QHash<int, QString> filters;        // 0x8
};

static inline void timestamp(const QString &)
{
}

QModelIndex TimeZoneModel::getIndex(const QString &timezone) const
{
    if (!rows.contains(timezone)) {
        qWarning() << "timezone not in model:" << timezone;
        return QModelIndex();
    }
    checkBuckets();
    int row = rows.value(timezone);
    int group = buckets->bucketIndex(buckets->bucketName(names[row]));
    QModelIndex parent = index(group, 0);
    QStringList content = buckets->bucketContent(group);
    QModelIndex result = index(content.indexOf(names[row]), 0, parent);
    return result;
}

QVariant TimeZoneModel::itemData(int row, int group, int role) const
{
    int i = row;
    if (row >= 0 && group >= 0) {
        checkBuckets();
        i = buckets->origItemIndex(group, row);
    }
    if (i < 0) {
        return QVariant();
    }
    if (i < regions.count()) {
        if (role == Qt::DisplayRole) {
            QStringList data;
            data << regions[i].country << subtitleStr(i);
            return data;
        }
        if (role == FilterRole) {
            return filterStr(i);
        }
        if (role == TimezoneRole) {
            return QVariant::fromValue(regions[i].city.timeZone());
        }
    }
    return QVariant();
}

int TimeZoneModel::groupCount() const
{
    checkBuckets();
    return buckets->bucketCount();
}

int TimeZoneModel::rowCountInGroup(int group) const
{
    if (group == -1) {
        return names.count();
    }
    checkBuckets();
    return buckets->bucketSize(group);
}

QString TimeZoneModel::groupTitle(int group) const
{
    checkBuckets();
    return buckets->bucketName(group);
}

void TimeZoneModel::checkBuckets() const
{
    if (!buckets) {
        const_cast<TimeZoneModel *>(this)->populateModel();
    }
    if (buckets->isEmpty()) {
        const_cast<TimeZoneModel *>(this)->fillBuckets();
    }
}

QString TimeZoneModel::toGmt(const QString &timezone) const
{
    if (rows.contains(timezone)) {
        return subtitleStr(rows.value(timezone));
    }
    if (!timezone.isEmpty()) {
        MeeGo::QmTime qmTime;
        int seconds = qmTime.getTimeDiff(time(0), timezone, "GMT");
        return toGmt(seconds * 1000);
    }
    return toGmt(0);
}

QString TimeZoneModel::timeZoneSubtitle(QString timezone)
{
    if (rows.isEmpty()) {
        MCity city;
        constructCityDb();
        return subtitleStr(subtitleFromCityDb(timezone, city), city);
    }
    if (rows.contains(timezone)) {
        return subtitleStr(rows.value(timezone));
    }
    return QString();
}

QString TimeZoneModel::toGmt(int offset) const
{
    return gmtCacher->toGmt(offset);
}

QString TimeZoneModel::subtitleStr(int row) const
{
    return subtitleStr(regions[row].name, regions[row].city);
}

TimeZoneModel *TimeZoneModel::instance()
{
    static TimeZoneModel model;
    model.setObjectName("TimeZoneModel");
    return &model;
}

QString TimeZoneModel::filterStr(int row) const
{
    int offset = regions[row].city.timeZoneTotalOffset(QDateTime::currentDateTimeUtc());
    return gmtCacher->toFilter(offset) % " " % names[row];
}

QString TimeZoneModel::subtitleStr(const QString &name, const MCity &city) const
{
    return toGmt(city.timeZoneTotalOffset(QDateTime::currentDateTimeUtc())) % " " % name;
}

TimeZoneModel::TimeZoneModel(QObject *parent) :
    MAbstractItemModel(parent),
#ifndef NON_MATCHING
    gmtCacher(new GmtCacher)
#else
    cityDb(0),
    gmtCacher(new GmtCacher),
    buckets(0)
#endif
{
    settings = Settings::instance();
    connect(settings, SIGNAL(localeChanged()), this, SLOT(retranslateList()));
    QTimer::singleShot(300, this, SLOT(populateModel()));
}

QString TimeZoneModel::subtitleFromCityDb(const QString &timezone, MCity &city)
{
    QList<MCity> cities = cityDb->citiesInTimeZone(timezone);
    if (cities.isEmpty()) {
        return QString();
    }
    QString name;
    if (cities.count() > 1) {
        name = qtTrId(qPrintable(cities[0].key())).split(QChar(156)).last()
               % settings->listSeparator()
               % qtTrId(qPrintable(cities[1].key())).split(QChar(156)).last();
    } else {
        name = qtTrId(qPrintable(cities[0].key())).split(QChar(156)).last();
    }
    city = cities[0];
    return name;
}

TimeZoneModel::~TimeZoneModel()
{
    delete gmtCacher;
}

void TimeZoneModel::populateModel()
{
    timestamp("populate_timezonemodel_start");
    constructCityDb();
    buckets = new MLocaleBuckets;

    QHash<QString, QSet<QString> > countries;
    cities = cityDb->cities();
    foreach (MCity city, cities) {
        QString country = qtTrId(qPrintable(city.country().key())).split(QChar(156)).last();
        countries[country].insert(city.timeZone());
    }
    regions.reserve(cities.count());

    QMap<QString, tRegionData> sorted;
    foreach (QString country, countries.keys()) {
        QSet<QString> timezones = countries.value(country);
        foreach (QString timezone, timezones) {
            MCity city;
            QString name = subtitleFromCityDb(timezone, city);
            if (name.isEmpty()) {
                continue;
            }
            QString key = country % " " % name;
            tRegionData data;
            data.name = name;
            data.city = city;
            data.country = country;
            data.timezone = timezone;
            sorted.insert(key, data);
        }
    }

    int row = 0;
    QMapIterator<QString, tRegionData> i(sorted);
    while (i.hasNext()) {
        i.next();
        names.append(i.key());
        regions.append(i.value());
        rows[i.value().timezone] = row++;
    }
    QTimer::singleShot(0, this, SLOT(fillBuckets()));
    timestamp("populate_timezonemodel_stop");
}

void TimeZoneModel::fillBuckets()
{
    timestamp("fill_buckets_start");
    if (buckets->isEmpty()) {
        buckets->setItems(names);
    }
    timestamp("fill_buckets_stop");
}

void TimeZoneModel::constructCityDb()
{
    if (!cityDb) {
        cityDb = new MLocationDatabase;
    }
}

void TimeZoneModel::updateData(const QModelIndex &first, const QModelIndex &last)
{
    emit dataChanged(first, last);
}

void TimeZoneModel::doRetranslateList()
{
    delete buckets;
    delete gmtCacher;
    gmtCacher = new GmtCacher;
    names.clear();
    regions.clear();
    rows.clear();
    populateModel();
    reset();
}

void TimeZoneModel::retranslateList()
{
    QTimer::singleShot(350, this, SLOT(doRetranslateList()));
}
