#ifndef INTERNETEDITORSHEET_H
#define INTERNETEDITORSHEET_H

#include "internetaccesspoint.h"
#include "simplesheet.h"
#include <QMap>
#include <QPointer>
#include <QString>
#include <QVariant>

class MWidget;

namespace ConnUi {

class AdvancedSettingsSheet;
class ConnectionWatcher;
class InternetAccessPointEditorInterface;

class InternetEditorSheet : public SimpleSheet    // sizeof 0x44
{
    Q_OBJECT

public:
    InternetEditorSheet(InternetAccessPoint iap, InternetAccessPointEditorInterface *editor);
    virtual ~InternetEditorSheet();
    virtual void accept();
    virtual void reject();

signals:
    void connecting();

private slots:
    void forgetActivated();
    void advancedSettingsActivated();
    void connecting(const InternetAccessPoint &iap);
    void connected(const InternetAccessPoint &iap);
    void disconnecting(const InternetAccessPoint &iap);
    void changeToManualDialogFinished(int result);

public:
    void setEditor(InternetAccessPointEditorInterface *newEditor);
    void setInternetAccessPoint(const InternetAccessPoint &iap);
    void initWidget();

private:
    InternetAccessPoint accessPoint;    // 0x20
    InternetAccessPointEditorInterface *editor;    // 0x2c
    QMap<QString, QVariant> savedProperties;    // 0x30
    MWidget *editorWidget;    // 0x34
    ConnectionWatcher *watcher;    // 0x38
    bool isConnected;    // 0x3c
    bool changedToManual;    // 0x3d
    bool forgotten;    // 0x3e
    QPointer<AdvancedSettingsSheet> advancedSheet;    // 0x40
};

}

#endif
