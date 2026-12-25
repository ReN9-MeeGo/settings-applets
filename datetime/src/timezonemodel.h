#ifndef TIMEZONEMODEL_H
#define TIMEZONEMODEL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractItemModel>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>

class MCity;

class TimeZoneModel : public MAbstractItemModel
{
    Q_OBJECT

public:
    explicit TimeZoneModel(QObject *);
    virtual ~TimeZoneModel();
    virtual int groupCount() const;
    virtual int rowCountInGroup(int) const;
    virtual QString groupTitle(int) const;
    virtual QVariant itemData(int, int, int) const;

public slots:
    void populateModel();

private slots:
    void fillBuckets();
    void retranslateList();
    void doRetranslateList();

public:
    void getIndex(const QString &) const;    // ?
    void checkBuckets() const;    // ?
    void toGmt(const QString &) const;    // ?
    void timeZoneSubtitle(QString);    // ?
    void subtitleStr(int) const;    // ?
    void subtitleStr(const QString &, const MCity &) const;    // ?
    void toGmt(int) const;    // ?
    void filterStr(int) const;    // ?
    void instance();    // ?
    void subtitleFromCityDb(const QString &, MCity &);    // ?
    void constructCityDb();    // ?
    void updateData(const QModelIndex &, const QModelIndex &);    // ?

private:
    // members: see notes
};

class GmtCacher
{

public:
    void toGmt(int);    // ?

private:
    // members: see notes
};

#endif
