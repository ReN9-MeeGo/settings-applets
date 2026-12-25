#ifndef REGIONMODEL_H
#define REGIONMODEL_H

#include <MAbstractItemModel>
#include <QStringList>

class MLocaleBuckets;

//! The regions, grouped by their first character.
class RegionModel : public MAbstractItemModel    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit RegionModel(QObject *parent = 0);
    virtual ~RegionModel();

    static RegionModel *instance();

    virtual int groupCount() const;
    virtual int rowCountInGroup(int group) const;
    virtual QString groupTitle(int group) const;
    virtual QVariant itemData(int row, int group, int role = Qt::DisplayRole) const;

    QModelIndex getIndex(const QString &region) const;
    QString getRegionName(const QString &region) const;
    //! Lets the views draw these rows again
    void updateData(const QModelIndex &first, const QModelIndex &last);
    void disableRetranslate(bool disable);

public slots:
    void retranslateList();

private:
    void populateModel();

    QStringList names;          // 0xc
    QStringList regions;        // 0x10
    MLocaleBuckets *buckets;    // 0x14
    bool retranslateDisabled;   // 0x18
};

#endif
