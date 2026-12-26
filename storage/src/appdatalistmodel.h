#ifndef APPDATALISTMODEL_H
#define APPDATALISTMODEL_H

#include "appdatalist.h"
#include <MAbstractItemModel>

//! The applications, sorted by the size of their data. They are added one by one.
class AppDataList::Model : public MAbstractItemModel    // sizeof 0x10
{
    Q_OBJECT

public:
    explicit Model(QObject *parent = 0);
    virtual ~Model();

    virtual int groupCount() const;
    virtual int rowCountInGroup(int group) const;
    virtual QString groupTitle(int group) const;
    virtual QVariant itemData(int row, int group, int role = Qt::DisplayRole) const;

private slots:
    void addToModel();

private:
    class Private;
    Private *d;     // 0xc
};

#endif
