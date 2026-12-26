#ifndef LANGUAGEMODEL_H
#define LANGUAGEMODEL_H

#include <MAbstractItemModel>
#include <QMap>
#include <QStringList>
#include <QVector>

class LangData    // sizeof 0x8
{
public:
    explicit LangData(const QString &id);

    QString id;     // 0x0
    QString name;   // 0x4
};

//! The languages, grouped by their first character.
class LanguageModel : public MAbstractItemModel    // sizeof 0x20
{
    Q_OBJECT

public:
    enum Role {
        DataRole = Qt::UserRole + 2,    //!< List of code and name
        NameRole = Qt::UserRole + 3
    };

    explicit LanguageModel(QObject *parent = 0);
    virtual ~LanguageModel();

    static LanguageModel *instance();

    virtual int groupCount() const;
    virtual int rowCountInGroup(int group) const;
    virtual QString groupTitle(int group) const;
    virtual QVariant itemData(int row, int group, int role = Qt::DisplayRole) const;

    QModelIndex getIndex(const QString &name) const;
    //! Lets the views draw these rows again
    void updateData(const QModelIndex &first, const QModelIndex &last);
    //! Fills the model again when the script of the current language is another one
    void retranslateModel();

private slots:
    void doRetranslateModel();

private:
    void populateModel();

    QList<LangData> languages;                  // 0xc
    QStringList titles;                         // 0x10
    QMap<int, QList<LangData> > groups;         // 0x14
    QMap<QString, QVector<int> > positions;     // 0x18, name to group and row
    int script;                                 // 0x1c
};

#endif
