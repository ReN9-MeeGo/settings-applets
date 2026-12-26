#ifndef INTERNETAPPLET_H
#define INTERNETAPPLET_H

#include "internetaccesspoint.h"
#include <DcpAppletIf>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVector>

class DcpBrief;
class DataCounterWidget;
class DcpWidget;
class MAction;

namespace ConnUi {

class ConnectionProcess;
class InternetAccessPointEditorInterface;
class InternetEditorSheet;
class InternetKnownNetworksWidget;
class InternetWidget;
class NewConnectionSheet;
class SimpleSheet;

class InternetApplet : public QObject, public DcpAppletIf    // sizeof 0x48
{
    Q_OBJECT
    Q_INTERFACES(DcpAppletIf)

public:
    enum Page { MainPage = 0, KnownNetworksPage = 1, DataCounterPage = 2 };

    InternetApplet();
    virtual ~InternetApplet();
    virtual void init();
    virtual DcpWidget *constructWidget(int widgetId);
    virtual QString title() const;
    virtual QVector<MAction *> viewMenuItems();
    virtual DcpBrief *constructBrief(int);

public slots:
    void connectActivated();

private slots:
    void registerDBusService();
    void connectionFinished();
    void connectionError(const QString &error);

public:
    void launchEditor(const QString &iap);
    InternetEditorSheet *connectionEditorWindow();
    SimpleSheet *newConnectionWindow();
    InternetAccessPoint currentInternetAccessPoint();
    DcpWidget *mainPage();
    DcpWidget *knownNetworksPage();
    DcpWidget *dataCounterPage();

private:
    QPointer<InternetWidget> mainWidget;    // 0xc
    QPointer<InternetKnownNetworksWidget> knownNetworksWidget;    // 0x10
    QPointer<InternetEditorSheet> editorSheet;    // 0x14
    QPointer<NewConnectionSheet> newConnectionSheet;    // 0x18
    QPointer<DataCounterWidget> dataCounterWidget;    // 0x1c
    int currentWidgetId;    // 0x20
    bool dbusRegistered;    // 0x24
    InternetAccessPoint selectedAccessPoint;    // 0x28
    InternetAccessPoint editedAccessPoint;    // 0x34
    InternetAccessPointEditorInterface *editor;    // 0x40
    ConnectionProcess *connectionProcess;    // 0x44
};

}

#endif
