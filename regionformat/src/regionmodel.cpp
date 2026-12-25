#include "regionmodel.h"
#include "businesslogic.h"
#include "regionconf.h"
#include <MLocaleBuckets>
#include <QVariant>

typedef QPair<QString, QString> RegionPair;

RegionModel *RegionModel::instance()
{
    static RegionModel *model = 0;
    if (!model) {
        model = new RegionModel;
    }
    return model;
}

RegionModel::RegionModel(QObject *parent) :
    MAbstractItemModel(parent),
    buckets(new MLocaleBuckets),
    retranslateDisabled(false)
{
    connect(BusinessLogic::instance(), SIGNAL(settingsChanged()), this, SLOT(retranslateList()));
    populateModel();
}

void RegionModel::retranslateList()
{
    if (retranslateDisabled) {
        return;
    }
    names.clear();
    regions.clear();
    delete buckets;
    buckets = new MLocaleBuckets;
    populateModel();
    reset();
}

void RegionModel::populateModel()
{
    RegionConf conf;
    QVector<RegionPair> available = conf.getAvailableRegions();
    foreach (RegionPair region, available) {
        names.append(region.first);
        regions.append(region.second);
    }
    buckets->setItems(names);
}

// UserRole + 1 and the filter role DecorationRole give the plain name
QVariant RegionModel::itemData(int row, int group, int role) const
{
    int item = row;
    if (group >= 0 && row >= 0) {
        item = buckets->origItemIndex(group, row);
    }
    if (item < names.count()) {
        if (role == Qt::UserRole + 1 || role == Qt::DecorationRole) {
            QString name = names.at(item);
            return name;
        } else if (role == Qt::DisplayRole) {
            QStringList data;
            data.append(names.at(item));
            data.append(regions.at(item));
            return data;
        }
    }
    return QVariant();
}

QModelIndex RegionModel::getIndex(const QString &region) const
{
    int row = regions.indexOf(region);
    if (row == -1) {
        return QModelIndex();
    }
    int bucket = buckets->bucketIndex(buckets->bucketName(names.at(row)));
    QModelIndex group = index(bucket, 0);
    QStringList content = buckets->bucketContent(bucket);
    QModelIndex result = index(content.indexOf(names.at(row)), 0, group);
    return result;
}

RegionModel::~RegionModel()
{
    delete buckets;
}

QString RegionModel::getRegionName(const QString &region) const
{
    int row = regions.indexOf(region);
    if (row == -1) {
        return "";
    }
    return names.at(row);
}

int RegionModel::groupCount() const
{
    return buckets->bucketCount();
}

int RegionModel::rowCountInGroup(int group) const
{
    if (group == -1) {
        return names.count();
    }
    return buckets->bucketSize(group);
}

QString RegionModel::groupTitle(int group) const
{
    return buckets->bucketName(group);
}

void RegionModel::updateData(const QModelIndex &first, const QModelIndex &last)
{
    emit dataChanged(first, last);
}

void RegionModel::disableRetranslate(bool disable)
{
    retranslateDisabled = disable;
}
