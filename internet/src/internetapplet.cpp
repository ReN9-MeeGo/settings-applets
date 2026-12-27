#include "internetapplet.h"
#include "connectionprocess.h"
#include "datacounterwidget.h"
#include "internetaccesspointeditorinterface.h"
#include "internetaccesspointfactory.h"
#include "internetbrief.h"
#include "interneteditorinterfaceadaptor.h"
#include "interneteditorsheet.h"
#include "internetknownnetworkswidget.h"
#include "internetwidget.h"
#include "newconnectionsheet.h"
#include "scanresult.h"
#include <MAction>
#include <MApplication>
#include <MLocale>
#include <MWindow>
#include <QDBusConnection>
#include <QTimer>

Q_EXPORT_PLUGIN2(internetapplet, ConnUi::InternetApplet)

namespace ConnUi {

InternetApplet::InternetApplet()
    : currentWidgetId(0),
      dbusRegistered(false),
      editor(0),
      connectionProcess(0)
{
}

DcpBrief *InternetApplet::constructBrief(int)
{
    return new InternetBrief(0);
}

InternetApplet::~InternetApplet()
{
    if (dbusRegistered) {
        QDBusConnection bus = QDBusConnection::sessionBus();
        bus.unregisterService("com.nokia.internetsettings");
        bus.unregisterObject("/");
    }
    if (editor) {
        delete editor;
        editor = 0;
    }
    if (connectionProcess) {
        delete connectionProcess;
        connectionProcess = 0;
    }
}

void InternetApplet::init()
{
    MLocale locale;
    locale.installTrCatalog("conn-dui-internet");
    locale.installTrCatalog("conn-dui-wlan");
    locale.installTrCatalog("conn-dui-cellular");
    MLocale::setDefault(locale);
}

void InternetApplet::registerDBusService()
{
    if (dbusRegistered) {
        return;
    }
    new InternetEditorInterfaceAdaptor(this);
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.registerObject("/internetsettings", this)) {
        qWarning("Unable to register IAP editor DBUS API!");
    } else if (!bus.registerService("com.nokia.internetsettings")) {
        qWarning("Unable to register IAP editor DBUS service!");
    }
    dbusRegistered = true;
}

DcpWidget *InternetApplet::constructWidget(int widgetId)
{
    currentWidgetId = widgetId;
    switch (widgetId) {
    case KnownNetworksPage:
        return knownNetworksPage();
    case DataCounterPage:
        return dataCounterPage();
    default:
        return mainPage();
    }
}

DcpWidget *InternetApplet::mainPage()
{
    if (!mainWidget) {
        mainWidget = new InternetWidget(this);
    }
    if (!dbusRegistered) {
        QTimer::singleShot(0, this, SLOT(registerDBusService()));
    }
    return mainWidget;
}

DcpWidget *InternetApplet::knownNetworksPage()
{
    if (!knownNetworksWidget) {
        knownNetworksWidget = new InternetKnownNetworksWidget(this);
    }
    return knownNetworksWidget;
}

DcpWidget *InternetApplet::dataCounterPage()
{
    if (!dataCounterWidget) {
        dataCounterWidget = new DataCounterWidget(true);
    }
    return dataCounterWidget;
}

void InternetApplet::launchEditor(const QString &iap)
{
    if (!mainWidget && !editorSheet) {
        qWarning("launchEditor() called, but no widget active!");
        return;
    }
    InternetAccessPointFactory factory;
    editedAccessPoint = selectedAccessPoint = factory.create(iap);
    if (!selectedAccessPoint.isValid()) {
        qWarning("launchEditor() called, but IAP %s does not exist.", iap.toUtf8().constData());
        return;
    }
    if (editor) {
        delete editor;
        editor = 0;
    }
    if (MApplication::activeWindow()) {
        MApplication::activeWindow()->raise();
    }
    if (editorSheet) {
        editor = factory.editor(&editedAccessPoint);
        editorSheet->setEditor(editor);
        editorSheet->setInternetAccessPoint(editedAccessPoint);
        return;
    }
    editorSheet = connectionEditorWindow();
#ifndef NON_MATCHING
    editorSheet->appear(MSceneWindow::DestroyWhenDone);
#else
    if (editorSheet) {
        editorSheet->appear(MSceneWindow::DestroyWhenDone);
    }
#endif
}

InternetEditorSheet *InternetApplet::connectionEditorWindow()
{
    if (!editorSheet) {
        editedAccessPoint = currentInternetAccessPoint();
        if (!editedAccessPoint.isValid()) {
            qWarning("Unable to create editor - no selected IAP!");
            return 0;
        }
        if (editor) {
            delete editor;
            editor = 0;
        }
        InternetAccessPointFactory factory;
        editor = factory.editor(&editedAccessPoint);
#ifdef NON_MATCHING
        if (!editor) {
            return 0;
        }
#endif
        editorSheet = new InternetEditorSheet(editedAccessPoint, editor);
        connect(editorSheet, SIGNAL(connecting()), this, SLOT(connectActivated()));
        selectedAccessPoint = InternetAccessPoint();
    }
    return editorSheet;
}

SimpleSheet *InternetApplet::newConnectionWindow()
{
    if (!newConnectionSheet) {
        editedAccessPoint = currentInternetAccessPoint();
        if (!editedAccessPoint.isValid()) {
            qWarning("Unable to create editor - no selected IAP!");
            return 0;
        }
        if (editor) {
            delete editor;
            editor = 0;
        }
        InternetAccessPointFactory factory;
        editor = factory.editor(&editedAccessPoint);
#ifdef NON_MATCHING
        if (!editor) {
            return 0;
        }
#endif
        newConnectionSheet = new NewConnectionSheet(editedAccessPoint, editor);
        selectedAccessPoint = InternetAccessPoint();
    }
    return newConnectionSheet;
}

InternetAccessPoint InternetApplet::currentInternetAccessPoint()
{
    if (selectedAccessPoint.isValid()) {
        return selectedAccessPoint;
    }
    if (knownNetworksWidget) {
        selectedAccessPoint = knownNetworksWidget->selectedInternetAccessPoint();
        if (selectedAccessPoint.isValid()) {
            return selectedAccessPoint;
        }
    }
    if (mainWidget) {
        InternetAccessPointFactory factory;
        QList<InternetAccessPoint> connections = factory.defaultConnections();
        foreach (InternetAccessPoint iap, connections) {
            if (iap.isValid() && iap.type().endsWith("NEW")) {
                selectedAccessPoint = iap;
                ScanResult scanResult(selectedAccessPoint);
                return factory.create(factory.filterScanResult(scanResult));
            }
        }
    }
    return InternetAccessPoint();
}

void InternetApplet::connectActivated()
{
    if (!connectionProcess) {
        connectionProcess = new ConnectionProcess(editedAccessPoint);
        connect(connectionProcess, SIGNAL(finished()), this, SLOT(connectionFinished()));
        connect(connectionProcess, SIGNAL(error(QString)), this, SLOT(connectionError(QString)));
        connectionProcess->start();
        if (knownNetworksWidget) {
            knownNetworksWidget->editorStartedConnecting();
        }
    }
}

void InternetApplet::connectionFinished()
{
    connectionProcess->deleteLater();
    connectionProcess = 0;
}

void InternetApplet::connectionError(const QString &)
{
    connectionProcess->deleteLater();
    connectionProcess = 0;
}

QString InternetApplet::title() const
{
    return QString();
}

QVector<MAction *> InternetApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

}
