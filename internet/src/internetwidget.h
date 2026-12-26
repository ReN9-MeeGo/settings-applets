#ifndef INTERNETWIDGET_H
#define INTERNETWIDGET_H

#include "internetaccesspoint.h"
#include <DcpWidget>
#include <QString>

class MButton;
class QGraphicsWidget;

namespace ConnUi {

class ConnectionWatcher;
class InternetApplet;

class InternetWidget : public DcpWidget    // sizeof 0x38
{
    Q_OBJECT

public:
    InternetWidget(InternetApplet *applet, QGraphicsWidget *parent = 0);
    virtual ~InternetWidget();
    virtual QString title() const;

protected slots:
    void disconnected(const InternetAccessPoint &iap);
    void connected(const InternetAccessPoint &iap);
    void openKnownNetworks();
    void openCreateNewConnection();
    void openSelectConnectionDialog();
    void openDataCounters();
    void connectButtonClicked();
    void changeToManualDialogFinished(int result);

public:
    void initWidget();

private:
    InternetApplet *applet;    // 0x20
    ConnectionWatcher *watcher;    // 0x24
    InternetAccessPoint accessPoint;    // 0x28
    MButton *connectButton;    // 0x34
};

}

#endif
