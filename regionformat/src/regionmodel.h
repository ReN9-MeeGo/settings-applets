#ifndef REGIONMODEL_H
#define REGIONMODEL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractItemModel>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>

class RegionModel : public MAbstractItemModel    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit RegionModel(QObject *);
    virtual ~RegionModel();
    virtual int groupCount() const;
    virtual int rowCountInGroup(int) const;
    virtual QString groupTitle(int) const;
    virtual QVariant itemData(int, int, int) const;

public slots:
    void retranslateList();

public:
    void instance();    // ?
    void populateModel();    // ?
    void getIndex(const QString &) const;    // ?
    void getRegionName(const QString &) const;    // ?
    void updateData(const QModelIndex &, const QModelIndex &);    // ?
    void disableRetranslate(bool);    // ?

private:
    // members: see notes
};

#endif
