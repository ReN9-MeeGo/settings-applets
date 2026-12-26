#include "operatorlist.h"

#include <MAbstractCellCreator>
#include <QItemSelectionModel>
#include "debug.h"
#include "operatoritem.h"

namespace CellularAdaptationUI
{

class ContentItemCreator : public MAbstractCellCreator<OperatorItem>
{
public:
    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;
};

}

void CellularAdaptationUI::ContentItemCreator::updateCell(const QModelIndex &index, MWidget *cell) const
{
    TRACE;
    if (!index.isValid())
        return;
    OperatorItem *item = qobject_cast<OperatorItem *>(cell);
    const QVariant value = index.data();
    const QStringList data = value.value<QStringList>();
    item->setTitle(data[0]);
    item->setIconId(data[1]);
    item->setSpinner(!data[2].isEmpty());
    item->setEnabled(data[3].isEmpty());
}

OperatorListModel::OperatorListModel(QObject *parent) :
    QAbstractListModel(parent)
{
    TRACE;
}

void OperatorList::removeOperators()
{
    TRACE;
    removeSelection();
    m_model->removeData();
}

void OperatorList::operatorClicked(const QModelIndex &index)
{
    int row = index.row();
    TRACE << row << selectionModel()->currentIndex().row() << selectionModel()->isSelected(index)
          << selectedIndex() << m_selected;
    if (m_selected == row)
        return;
    setSpinner(false, m_selected);
    m_selected = row;
    TRACE << "emit" << row;
    emit operatorSelected(row);
}

bool OperatorList::updateEntry(int row, OperatorEntry entry)
{
    if (!m_model->hasIndex(row, 0))
        return false;
    QModelIndex index = m_model->index(row, 0);
    if (!index.isValid())
        return false;
    return m_model->setData(index, convert(entry), Qt::DisplayRole);
}

OperatorList::OperatorList(QGraphicsItem *parent) :
    MList(parent),
    m_model(0),
    m_selected(-1)
{
    TRACE;
    setViewType("fast");
    setCellCreator(new CellularAdaptationUI::ContentItemCreator());
    m_model = new OperatorListModel(this);
    setItemModel(m_model);
    setSelectionModel(new QItemSelectionModel(m_model));
}

void OperatorList::select(int index)
{
    TRACE << "Selected index:" << index << "exists:" << m_model->hasIndex(index, 0);
    if (m_selected == index)
        return;
    removeSelection();
    if (index >= 0 && m_model->hasIndex(index, 0)) {
        m_selected = index;
        selectItem(m_model->index(index, 0));
    }
}

void OperatorList::insertOperators(int selected, const QList<OperatorEntry> &operators)
{
    TRACE;
    removeOperators();
    m_model->addData(operators);
    select(selected);
}

MWidget *CellularAdaptationUI::ContentItemCreator::createCell(const QModelIndex &index, MWidgetRecycler &recycler) const
{
    MWidget *cell = recycler.take(OperatorItem::staticMetaObject.className());
    if (!cell)
        cell = new OperatorItem();
    updateCell(index, cell);
    return cell;
}

OperatorListModel::~OperatorListModel()
{
    TRACE;
    removeData();
}

int OperatorListModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_operators.count();
}

void OperatorListModel::addData(const QList<OperatorEntry> &operators)
{
    TRACE << operators.first().name << operators.first().icon << operators.first().spinner;
    beginInsertRows(QModelIndex(), 0, operators.count() - 1);
    m_operators = operators;
    endInsertRows();
}

OperatorList::~OperatorList()
{
}

QStringList OperatorList::convert(const OperatorEntry &entry)
{
    return QStringList() << entry.name << entry.icon << entry.spinner << entry.disabled;
}

bool OperatorList::setSpinner(bool on, int row)
{
    if (!m_model->hasIndex(row, 0))
        return false;
    QModelIndex index = m_model->index(row, 0);
    if (!index.isValid())
        return false;
    QVariant value = index.data();
    const QStringList data = value.value<QStringList>();
    if (on)
        data[2] = "spin now!";
    else
        data[2] = "";
    return m_model->setData(index, data, Qt::DisplayRole);
}

bool OperatorListModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    Q_UNUSED(role);
    TRACE;
    if (index.row() >= 0 && index.row() < m_operators.count()) {
        m_operators[index.row()] = OperatorList::convert(value.toStringList());
        emit dataChanged(index, index);
        return true;
    }
    return false;
}

void OperatorList::setSelectionMode(MList::SelectionMode mode)
{
    if (mode == MList::NoSelection)
        disconnect(this, SIGNAL(itemClicked(QModelIndex)), this, SLOT(operatorClicked(QModelIndex)));
    else
        connect(this, SIGNAL(itemClicked(QModelIndex)), this, SLOT(operatorClicked(QModelIndex)), Qt::UniqueConnection);
    MList::setSelectionMode(mode);
}

int OperatorList::selectedIndex()
{
    return m_selected;
}

QVariant OperatorListModel::data(const QModelIndex &index, int role) const
{
    if (index.isValid() && index.row() < m_operators.count() && role == Qt::DisplayRole) {
        OperatorEntry entry = m_operators.at(index.row());
        return QStringList() << entry.name << entry.icon << entry.spinner << entry.disabled;
    }
    return QVariant();
}

OperatorEntry OperatorList::convert(const QStringList &data)
{
    return OperatorEntry(data[0], data[1], data[2], data[3]);
}

void OperatorList::removeSelection()
{
    TRACE;
    setSpinner(false, m_selected);
    selectionModel()->clearSelection();
    m_selected = -1;
}

int OperatorList::count()
{
    return m_model->rowCount();
}

void OperatorListModel::removeData()
{
    if (m_operators.count() > 0) {
        beginRemoveRows(QModelIndex(), 0, m_operators.count() - 1);
        QList<OperatorEntry>::iterator it = m_operators.begin();
        while (it != m_operators.end())
            it = m_operators.erase(it);
        endRemoveRows();
    }
}
