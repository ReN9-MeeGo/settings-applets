#ifndef INTERNETKNOWNNETWORKSWIDGET_H
#define INTERNETKNOWNNETWORKSWIDGET_H

#include "internetaccesspoint.h"
#include <DcpWidget>
#include <QString>

class MLinearLayoutPolicy;
class QGraphicsWidget;

namespace ConnUi {

class ConnectionList;
class ConnectionModel;
class ConnectionProcess;
class InternetApplet;

class InternetKnownNetworksWidget : public DcpWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    InternetKnownNetworksWidget(InternetApplet *applet, QGraphicsWidget *parent = 0);
    virtual ~InternetKnownNetworksWidget();
    virtual QString title() const;

protected slots:
    void internetAccessPointSelected();
    void internetAccessPointConnectSelected();
    void internetAccessPointDisconnectSelected();
    void connectionError(const QString &error);
    void editorStartedConnecting();
    void modelUpdated();
    void changeToManualDialogFinished(int result);

public:
    void initWidget();
    InternetAccessPoint selectedInternetAccessPoint() const;

private:
    friend class InternetApplet;    // calls editorStartedConnecting()

    InternetApplet *applet;    // 0x20
    ConnectionModel *model;    // 0x24
    ConnectionList *list;    // 0x28
    ConnectionProcess *connectionProcess;    // 0x2c
    InternetAccessPoint accessPoint;    // 0x30
    MLinearLayoutPolicy *listPolicy;    // 0x3c
    MLinearLayoutPolicy *emptyPolicy;    // 0x40
};

}

#endif
