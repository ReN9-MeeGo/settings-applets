#ifndef FLATCONNECTIONUIMODEL_H
#define FLATCONNECTIONUIMODEL_H

#include <QAbstractProxyModel>
#include <QModelIndex>
#include <QObject>
#include <QVariant>

namespace ConnUi {

class ConnectionModel;
class FlatConnectionUiModelPrivate;

class FlatConnectionUiModel : public QAbstractProxyModel    // sizeof 0xc
{
    Q_OBJECT

public:
    FlatConnectionUiModel(ConnectionModel *, QObject *);
    virtual ~FlatConnectionUiModel();
    virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const;
    virtual QModelIndex parent(const QModelIndex &) const;
    virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;
    virtual QVariant data(const QModelIndex &, int) const;
    virtual QModelIndex mapToSource(const QModelIndex &) const;
    virtual QModelIndex mapFromSource(const QModelIndex &) const;

private slots:
    void sourceDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight);
    void sourceRowsInserted(const QModelIndex &parent, int start, int end);
    void sourceRowsRemoved(const QModelIndex &parent, int start, int end);

private:
    FlatConnectionUiModelPrivate *d_ptr;
};

}

#endif
