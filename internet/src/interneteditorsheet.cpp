#include "interneteditorsheet.h"
#include "advancedsettingssheet.h"
#include "connectionwatcher.h"
#include "dialoghelperwidget.h"
#include "internetaccesspointeditorinterface.h"
#include "internetaccesspointfactory.h"
#include <MLocale>
#include <MMessageBox>
#include <MWidget>

namespace ConnUi {

void InternetEditorSheet::accept()
{
    if (advancedSheet) {
        advancedSheet->reject();
    }
    InternetAccessPointEditorInterface::ValidationResult result = editor->validate(false, true);
    if (result == InternetAccessPointEditorInterface::CannotSave) {
        MMessageBox messageBox(qtTrId("qtn_conn_error_cant_save"), qtTrId("qtn_conn_error_cant_save_info"),
                               M::YesButton | M::NoButton);
        messageBox.exec();
        if (messageBox.result() == M::CancelButton || messageBox.result() == M::NoButton) {
            return;
        }
        reject();
        return;
    } else if (result == InternetAccessPointEditorInterface::Invalid) {
        return;
    }
    editor->saveChanges();
    if (changedToManual) {
        accessPoint.setProperty("autoconnect", false);
    }
    savedProperties = accessPoint.properties();
    disappear();
    SimpleSheet::accept();
}

InternetEditorSheet::InternetEditorSheet(InternetAccessPoint iap, InternetAccessPointEditorInterface *editor)
    : editor(0),
      editorWidget(0),
      watcher(0),
      isConnected(false),
      changedToManual(false),
      forgotten(false)
{
    setStyleName("Inverted");
    setAcceptLabel(qtTrId("qtn_comm_save"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    setEditor(editor);
    setInternetAccessPoint(iap);
}

void InternetEditorSheet::connecting(const InternetAccessPoint &)
{
    isConnected = true;
}

InternetEditorSheet::~InternetEditorSheet()
{
    reject();
    delete watcher;
}

void InternetEditorSheet::reject()
{
    if (isRejected() || forgotten) {
        return;
    }
    if (advancedSheet) {
        advancedSheet->reject();
    }
    accessPoint.setProperties(savedProperties);
    SimpleSheet::reject();
    disappear();
}

void InternetEditorSheet::changeToManualDialogFinished(int result)
{
    if (result == M::OkButton) {
        changedToManual = true;
        accessPoint.setProperty("autoconnect", false);
        accessPoint.disconnect();
        accept();
    }
}

void InternetEditorSheet::setEditor(InternetAccessPointEditorInterface *newEditor)
{
#ifndef NON_MATCHING
    if (newEditor) {
        setTitle(newEditor->editorTitle());
    }
#endif
    editor = newEditor;
#ifdef NON_MATCHING
    if (!editor) {
        return;
    }
    setTitle(editor->editorTitle());
#endif
    connect(editor, SIGNAL(forgetActivated()), this, SLOT(forgetActivated()));
    connect(editor, SIGNAL(advancedSettingsActivated()), this, SLOT(advancedSettingsActivated()));
    connect(editor, SIGNAL(mandatoryValuesProvidedChanged(bool)), this, SLOT(setAcceptEnabled(bool)));
    setAcceptEnabled(editor->mandatoryValuesProvided());
}

void InternetEditorSheet::initWidget()
{
    if (!editor) {
        return;
    }
    if (advancedSheet) {
        advancedSheet->reject();
    }
    if (editorWidget) {
        editorWidget->close();
    }
    editorWidget = editor->editorWidget(this);
    setContent(new DialogHelperWidget(editorWidget));
}

void InternetEditorSheet::forgetActivated()
{
    if (accessPoint.type() == "GPRS") {
        InternetAccessPointFactory factory;
        factory.restoreBackup(accessPoint.id());
        forgotten = true;
        disappear();
    } else {
        if (isConnected) {
            accessPoint.disconnect();
        }
        accessPoint.deleteConfiguration();
        savedProperties = QMap<QString, QVariant>();
        disappear();
    }
}

void InternetEditorSheet::setInternetAccessPoint(const InternetAccessPoint &iap)
{
    if (accessPoint == iap) {
        return;
    }
    accessPoint = iap;
    savedProperties = iap.properties();
    delete watcher;
    if (advancedSheet) {
        advancedSheet->reject();
    }
    watcher = new ConnectionWatcher(accessPoint);
    connect(watcher, SIGNAL(connecting(InternetAccessPoint)), this, SLOT(connecting(InternetAccessPoint)));
    connect(watcher, SIGNAL(connected(InternetAccessPoint)), this, SLOT(connected(InternetAccessPoint)));
    connect(watcher, SIGNAL(disconnecting(InternetAccessPoint)), this, SLOT(disconnecting(InternetAccessPoint)));
    initWidget();
}

void InternetEditorSheet::advancedSettingsActivated()
{
    if (editor->validate(false, false) != InternetAccessPointEditorInterface::Valid) {
        return;
    }
    editor->saveChanges();
    if (advancedSheet) {
        advancedSheet->reject();
    }
    advancedSheet = new AdvancedSettingsSheet(accessPoint, editor);
    advancedSheet->appear(MSceneWindow::DestroyWhenDone);
}

void InternetEditorSheet::connected(const InternetAccessPoint &)
{
    isConnected = true;
}

void InternetEditorSheet::disconnecting(const InternetAccessPoint &)
{
    isConnected = false;
}

}
