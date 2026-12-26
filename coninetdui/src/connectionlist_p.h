#ifndef CONNECTIONLIST_P_H
#define CONNECTIONLIST_P_H

#include <MAbstractCellCreator>
#include <QList>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QTimer>
#include "connectionlistitem.h"
#include "internetaccesspoint.h"
#include "internetaccesspointfactory.h"
#include "scanresult.h"

class MListItem;
class MWidget;
class MWidgetRecycler;
class QAbstractProxyModel;
class QItemSelectionModel;
class QPointF;
class QSignalMapper;

namespace ConnUi {

class ConnectionList;
class ConnectionModel;
class InetSettingsModel;
class OfflineMode;

class ConnectionListPrivate : public QObject    // sizeof 0x7c
{
    Q_OBJECT

public:
    explicit ConnectionListPrivate(ConnectionList *);
    virtual ~ConnectionListPrivate();

public slots:
    void connectionSelected(const QModelIndex &proxyIndex);
    void connectionLongTapped(const QModelIndex &proxyIndex, const QPointF &position);
    void setAutomaticTriggered(int row);
    void setManualTriggered(int row);
    void editConnectionTriggered(int row);
    void connectConnectionTriggered(int row);
    void disconnectConnectionTriggered(int row);
    void forgetConnectionTriggered(int row);
    void updateScan();
    void followSelection();
    void unfollowSelection();

public:
    bool createSelectedAccessPoints(const QModelIndex &index, bool activate, bool createAccessPoints);
    void createAction(const QString &text, QSignalMapper *mapper, int row);

    ConnectionList *q_ptr;    // 0x8
    ConnectionModel *model;
    QAbstractProxyModel *proxyModel;    // 0x10
    QList<ScanResult> selectedResults;
    QList<InternetAccessPoint> selectedAccessPoints;
    InetSettingsModel *settings;
    OfflineMode *offlineMode;    // 0x20
    // each action exists only while its mapper does
    QSignalMapper *automaticMapper;
    QSignalMapper *manualMapper;
    QSignalMapper *editMapper;
    QSignalMapper *connectMapper;    // 0x30
    QSignalMapper *disconnectMapper;
    QSignalMapper *forgetMapper;
    QTimer *scanTimer;
    int scanDelay;    // 0x40
    bool scanStarted;
    bool displayed;
    bool clearModelOnEnterDisplayEvent;
    bool headerSuppressionEnabled;
    bool drillDownIconShown;    // 0x48
    bool accessPointCreationEnabled;
    bool followSelectionEnabled;
    QTimer scrollTimer;    // 0x4c
    QTimer scrollPauseTimer;    // 0x64
};

class ConnectionListCellCreator : public MAbstractCellCreator<ConnectionListItem>    // sizeof 0x28
{
public:
    ConnectionListCellCreator(QItemSelectionModel *selectionModel, ConnectionListPrivate *listPrivate);
    virtual ~ConnectionListCellCreator();
    virtual MWidget *createCell(const QModelIndex &index, MWidgetRecycler &recycler) const;
    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;

private:
    ConnectionListItem *createListItem(MWidgetRecycler &recycler, const QString &identifier) const;
    void updateListItemMode(const QModelIndex &index, MListItem *item) const;

    InternetAccessPointFactory factory;    // 0x14
    QItemSelectionModel *selectionModel;
    ConnectionListPrivate *list;
};

}

#endif
