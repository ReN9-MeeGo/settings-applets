#ifndef OPERATORLIST_H
#define OPERATORLIST_H

#include <MList>
#include <QAbstractListModel>
#include <QList>
#include <QModelIndex>
#include <QString>
#include <QStringList>
#include <QVariant>

class QGraphicsItem;

// One line of the operator list. The model hands it out as a QStringList.
class OperatorEntry    // sizeof 0x10
{
public:
    OperatorEntry(const QString &name, const QString &icon, const QString &spinner, const QString &disabled) :
        name(name),
        icon(icon),
        spinner(spinner),
        disabled(disabled)
    {
    }

    QString name;        // 0x0
    QString icon;        // 0x4
    QString spinner;     // 0x8, not empty: spinner instead of the icon
    QString disabled;    // 0xc, not empty: item is disabled
};

class OperatorListModel : public QAbstractListModel    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit OperatorListModel(QObject *parent);
    virtual ~OperatorListModel();

    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &index, int role) const;
    virtual bool setData(const QModelIndex &index, const QVariant &value, int role);

    void addData(const QList<OperatorEntry> &operators);
    void removeData();

private:
    QList<OperatorEntry> m_operators;    // 0x8
};

class OperatorList : public MList    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit OperatorList(QGraphicsItem *parent);
    virtual ~OperatorList();

    void insertOperators(int selected, const QList<OperatorEntry> &operators);
    void removeOperators();
    bool setSpinner(bool on, int row);
    bool updateEntry(int row, OperatorEntry entry);
    void setSelectionMode(MList::SelectionMode mode);
    int count();
    int selectedIndex();

    static QStringList convert(const OperatorEntry &entry);
    static OperatorEntry convert(const QStringList &data);

signals:
    void operatorSelected(int index);

public slots:
    void removeSelection();
    void select(int index);

private slots:
    void operatorClicked(const QModelIndex &index);

private:
    OperatorListModel *m_model;    // 0x1c
    int m_selected;                // 0x20
};

#endif
