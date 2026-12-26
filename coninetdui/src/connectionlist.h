#ifndef CONNECTIONLIST_H
#define CONNECTIONLIST_H

#include <MList>
#include <QList>
#include "internetaccesspoint.h"
#include "scanresult.h"

class MWidget;
class QAbstractProxyModel;

namespace ConnUi {

class ConnectionListPrivate;
class ConnectionModel;

class ConnectionList : public MList    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(bool editActionEnabled READ isEditActionEnabled WRITE setEditActionEnabled)
    Q_PROPERTY(bool connectActionEnabled READ isConnectActionEnabled WRITE setConnectActionEnabled)
    Q_PROPERTY(bool forgetActionEnabled READ isForgetActionEnabled WRITE setForgetActionEnabled)
    Q_PROPERTY(bool clearModelOnEnterDisplayEvent READ isClearModelOnEnterDisplayEvent WRITE setClearModelOnEnterDisplayEvent)
    Q_PROPERTY(bool headerSuppressionEnabled READ isHeaderSuppressionEnabled WRITE setHeaderSuppressionEnabled)
    Q_PROPERTY(bool followSelectionEnabled READ isFollowSelectionEnabled WRITE setFollowSelectionEnabled)
    Q_PROPERTY(bool internetAccessPointCreationEnabled READ isInternetAccessPointCreationEnabled WRITE setInternetAccessPointCreationEnabled)

public:
    explicit ConnectionList(MWidget *parent = 0);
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
    void setConnectionModel(ConnectionModel *model, QAbstractProxyModel *proxyModel = 0);
    QList<InternetAccessPoint> selectedInternetAccessPoints();
    QList<ScanResult> selectedScanResults() const;
    void setEditActionEnabled(bool);
    void setConnectActionEnabled(bool);
    void setForgetActionEnabled(bool);
    void setFollowSelectionEnabled(bool);
    bool isFollowSelectionEnabled() const;
    void setInternetAccessPointCreationEnabled(bool);
    bool isInternetAccessPointCreationEnabled() const;
    void setClearModelOnEnterDisplayEvent(bool);
    bool isClearModelOnEnterDisplayEvent() const;
    void setShowDrillDownIcon(bool);
    void setHeaderSuppressionEnabled(bool);
    bool isHeaderSuppressionEnabled();
    bool isForgetActionEnabled() const;
    bool isConnectActionEnabled() const;
    bool isEditActionEnabled() const;

private:
    friend class ConnectionListPrivate;
    ConnectionListPrivate *d_ptr;    // 0x1c
};

}

#endif
