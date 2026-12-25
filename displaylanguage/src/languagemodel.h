#ifndef LANGUAGEMODEL_H
#define LANGUAGEMODEL_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractItemModel>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>

class LanguageModel : public MAbstractItemModel
{
    Q_OBJECT

public:
    explicit LanguageModel(QObject *);
    virtual ~LanguageModel();
    virtual int groupCount() const;
    virtual int rowCountInGroup(int) const;
    virtual QString groupTitle(int) const;
    virtual QVariant itemData(int, int, int) const;

private slots:
    void doRetranslateModel();

public:
    void instance();    // ?
    void retranslateModel();    // ?
    void populateModel();    // ?
    void getIndex(const QString &) const;    // ?
    void updateData(const QModelIndex &, const QModelIndex &);    // ?

private:
    // members: see notes
};

class LangData
{

public:
    explicit LangData(const QString &);
    ~LangData();

private:
    // members: see notes
};

#endif
