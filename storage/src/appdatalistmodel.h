#ifndef APPDATALISTMODEL_H
#define APPDATALISTMODEL_H

// Draft by hand from the exported names. "?" marks a return type that is not known yet.

#include "appdatalist.h"
#include <MAbstractItemModel>

class AppDataList::Model : public MAbstractItemModel
{
    Q_OBJECT

public:
    explicit Model(QObject *parent = 0);
    virtual ~Model();

    virtual int groupCount() const;
    virtual int rowCountInGroup(int group) const;
    virtual QString groupTitle(int group) const;
    virtual QVariant itemData(int row, int group, int role) const;

private slots:
    void addToModel();

private:
    class Private;    // has enqueue() and populateEntries()
    // members: see notes
};

#endif
