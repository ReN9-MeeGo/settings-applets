#include "languagemodel.h"
#include "dcpdisplaylangconf.h"
#include <QDebug>
#include <QVariant>

int LanguageModel::groupCount() const
{
    return titles.count();
}

LangData::LangData(const QString &id)
{
    this->id = id;
    name = DcpDisplayLangConf::instance()->fullName(id);
}

void LanguageModel::updateData(const QModelIndex &first, const QModelIndex &last)
{
    emit dataChanged(first, last);
}

LanguageModel::LanguageModel(QObject *parent) :
    MAbstractItemModel(parent),
    script(-1)
{
    script = DcpDisplayLangConf::instance()->scriptClass();
    populateModel();
}

LanguageModel *LanguageModel::instance()
{
    static LanguageModel model;
    model.setObjectName("LanguageModel");
    return &model;
}

void LanguageModel::retranslateModel()
{
    int newScript = DcpDisplayLangConf::instance()->scriptClass();
    if (newScript != script) {
        qDebug() << "script changed from" << script << "to" << newScript;
        script = newScript;
        doRetranslateModel();
    }
}

QModelIndex LanguageModel::getIndex(const QString &name) const
{
    if (!positions.contains(name)) {
        qWarning() << "language not in model:" << name;
        return QModelIndex();
    }
    QVector<int> position = positions.value(name);
    QModelIndex group = index(position[0], 0);
    QModelIndex result = index(position[1], 0, group);
    return result;
}

int LanguageModel::rowCountInGroup(int group) const
{
    if (group == -1) {
        return languages.count();
    }
    return groups.value(group).count();
}

QVariant LanguageModel::itemData(int row, int group, int role) const
{
    LangData language("");
    if (group >= 0 && row >= 0) {
        language = groups.value(group).at(row);
    } else {
        language = languages.at(row);
    }
    QStringList data;
    switch (role) {
    case DataRole:
        data.append(language.id);
        data.append(language.name);
        return data;
    default:
        return language.name;
    }
}

void LanguageModel::populateModel()
{
    QStringList ids = DcpDisplayLangConf::instance()->availableDisplayLanguages();
    foreach (QString id, ids) {
        LangData language(id);
        languages.append(language);

        QString title = language.name.left(1);
        // The two Chinese languages share the group "Zhongwen"
        if (*title.data() == QChar(0x4e2d) || *title.data() == QChar(0x7e41)) {
            title = QChar(0x4e2d);
            title += QChar(0x6587);
        }
        int group = titles.indexOf(title);
        if (group == -1) {
            titles.append(title);
            group = titles.count() - 1;
        }
        groups[group].append(language);

        QVector<int> position(2);
        position[0] = group;
        position[1] = groups[group].count() - 1;
        positions[language.name] = position;
    }
}

QString LanguageModel::groupTitle(int group) const
{
    if (group >= 0 && group < titles.count()) {
        return titles.at(group);
    }
    return QString();
}

void LanguageModel::doRetranslateModel()
{
    beginResetModel();
    positions.clear();
    languages.clear();
    titles.clear();
    groups.clear();
    populateModel();
    reset();
    endResetModel();
}

LanguageModel::~LanguageModel()
{
}
