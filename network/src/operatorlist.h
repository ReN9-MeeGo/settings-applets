#ifndef OPERATORLIST_H
#define OPERATORLIST_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MList>
#include <QAbstractListModel>
#include <QList>
#include <QModelIndex>
#include <QObject>
#include <QStringList>
#include <QVariant>
#include "operatorcontainer.h"

class QGraphicsItem;

class OperatorListModel : public QAbstractListModel    // sizeof 0xc
{
    Q_OBJECT

public:
    explicit OperatorListModel(QObject *);
    virtual ~OperatorListModel();
    virtual int rowCount(const QModelIndex &) const;
    virtual QVariant data(const QModelIndex &, int) const;
    virtual bool setData(const QModelIndex &, const QVariant &, int);

public:
    void addData(QList<OperatorEntry> const &);    // ?
    void removeData();    // ?

private:
    // members: see notes
};

class OperatorList : public MList    // sizeof 0x24
{
    Q_OBJECT

public:
    explicit OperatorList(QGraphicsItem *);
    virtual ~OperatorList();

signals:
    void operatorSelected(int);

public slots:
    void removeSelection();
    void select(int index);

private slots:
    void operatorClicked(const QModelIndex &index);

public:
    void insertOperators(int, QList<OperatorEntry> const &);    // ?
    void removeOperators();    // ?
    void setSpinner(bool, int);
    void updateEntry(int, OperatorEntry);    // ?
    void convert(const OperatorEntry &);    // ?
    void setSelectionMode(MList::SelectionMode);
    void count();    // ?
    void selectedIndex();    // ?
    void convert(const QStringList &);    // ?

private:
    // members: see notes
};

#endif
