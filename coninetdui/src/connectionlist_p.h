#ifndef CONNECTIONLIST_P_H
#define CONNECTIONLIST_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QModelIndex>
#include <QObject>
#include <QString>

class QPointF;
class QSignalMapper;

namespace ConnUi {

class ConnectionList;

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
    void createSelectedAccessPoints(const QModelIndex &, bool, bool);    // ?
    void createAction(const QString &, QSignalMapper *, int);    // ?

private:
    // members: see notes
};

}

#endif
