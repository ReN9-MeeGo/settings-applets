#ifndef TIMEZONEMODEL_H
#define TIMEZONEMODEL_H

#include <MAbstractItemModel>
#include <mcity.h>
#include <MLocale>
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

class MLocaleBuckets;
class MLocationDatabase;
class Settings;

struct tRegionData    // sizeof 0x14
{
    QString name;           // 0x0
    QString country;        // 0x4
    MCity city;             // 0x8
    QString timezone;       // 0x10
};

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

    QString toGmt(int offset);
    QString toFilter(int offset);

private:
    MLocale *locale;                    // 0x0
    QHash<int, QString> gmts;           // 0x4
    QHash<int, QString> filters;        // 0x8
};

//! The time zones grouped by the first letter of the country.
class TimeZoneModel : public MAbstractItemModel    // sizeof 0x2c
{
    Q_OBJECT

public:
    enum { FilterRole = Qt::UserRole + 1, TimezoneRole };

    explicit TimeZoneModel(QObject *parent = 0);
    virtual ~TimeZoneModel();

    static TimeZoneModel *instance();

    virtual int groupCount() const;
    virtual int rowCountInGroup(int group) const;
    virtual QString groupTitle(int group) const;
    virtual QVariant itemData(int row, int group, int role) const;

    QModelIndex getIndex(const QString &timezone) const;
    QString timeZoneSubtitle(QString timezone);
    QString toGmt(const QString &timezone) const;
    void updateData(const QModelIndex &first, const QModelIndex &last);

public slots:
    void populateModel();

private slots:
    void fillBuckets();
    void retranslateList();
    void doRetranslateList();

private:
    void constructCityDb();
    void checkBuckets() const;
    QString subtitleFromCityDb(const QString &timezone, MCity &city);
    QString subtitleStr(int row) const;
    QString subtitleStr(const QString &name, const MCity &city) const;
    QString toGmt(int offset) const;
    QString filterStr(int row) const;

    MLocationDatabase *cityDb;          // 0xc
    QList<MCity> cities;                // 0x10
    MLocaleBuckets *buckets;            // 0x14
    GmtCacher *gmtCacher;               // 0x18
    QStringList names;                  // 0x1c
    QVector<tRegionData> regions;       // 0x20
    QHash<QString, int> rows;           // 0x24
    Settings *settings;                 // 0x28
};

#endif
