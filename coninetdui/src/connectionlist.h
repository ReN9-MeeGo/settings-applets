#ifndef CONNECTIONLIST_H
#define CONNECTIONLIST_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MAbstractCellCreator>
#include <MList>
#include <QModelIndex>
#include <QString>
#include "connectionlistitem.h"

class MListItem;
class MWidget;
class MWidgetRecycler;
class QAbstractProxyModel;
class QItemSelectionModel;

namespace ConnUi {

class ConnectionListPrivate;
class ConnectionModel;

class ConnectionListCellCreator : public MAbstractCellCreator<ConnectionListItem>    // sizeof 0x28
{

public:
    ConnectionListCellCreator(QItemSelectionModel *, ConnectionListPrivate *);
    virtual ~ConnectionListCellCreator();
    virtual MWidget *createCell(const QModelIndex &, MWidgetRecycler &) const;
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

public:
    void createListItem(MWidgetRecycler &, const QString &) const;    // ?
    void updateListItemMode(const QModelIndex &, MListItem *) const;    // ?

private:
    // members: see notes
};

class ConnectionList : public MList    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool editActionEnabled READ editActionEnabled WRITE setEditActionEnabled)
    Q_PROPERTY(bool connectActionEnabled READ connectActionEnabled WRITE setConnectActionEnabled)
    Q_PROPERTY(bool forgetActionEnabled READ forgetActionEnabled WRITE setForgetActionEnabled)
    Q_PROPERTY(bool clearModelOnEnterDisplayEvent READ clearModelOnEnterDisplayEvent WRITE setClearModelOnEnterDisplayEvent)
    Q_PROPERTY(bool headerSuppressionEnabled READ headerSuppressionEnabled WRITE setHeaderSuppressionEnabled)
    Q_PROPERTY(bool followSelectionEnabled READ followSelectionEnabled WRITE setFollowSelectionEnabled)
    Q_PROPERTY(bool internetAccessPointCreationEnabled READ internetAccessPointCreationEnabled WRITE setInternetAccessPointCreationEnabled)

public:
    explicit ConnectionList(MWidget *);
    virtual ~ConnectionList();
    virtual void enterDisplayEvent();
    virtual void exitDisplayEvent();

signals:
    void internetAccessPointSelected();
    void internetAccessPointEditSelected();
    void internetAccessPointConnectSelected();
    void internetAccessPointDisconnectSelected();

public slots:
    void scrollToSelected();

public:
    void setConnectionModel(ConnectionModel *, QAbstractProxyModel *);
    void selectedInternetAccessPoints();    // ?
    void selectedScanResults() const;    // ?
    void setEditActionEnabled(bool);
    void setConnectActionEnabled(bool);
    void setForgetActionEnabled(bool);
    void setFollowSelectionEnabled(bool);
    void isFollowSelectionEnabled() const;    // ?
    void setInternetAccessPointCreationEnabled(bool);
    void isInternetAccessPointCreationEnabled() const;    // ?
    void setClearModelOnEnterDisplayEvent(bool);
    void isClearModelOnEnterDisplayEvent() const;    // ?
    void setShowDrillDownIcon(bool);
    void setHeaderSuppressionEnabled(bool);
    void isHeaderSuppressionEnabled();    // ?
    void isForgetActionEnabled() const;    // ?
    void isConnectActionEnabled() const;    // ?
    void isEditActionEnabled() const;    // ?

private:
    // members: see notes
};

}

#endif
