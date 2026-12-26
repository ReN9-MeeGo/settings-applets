#include "newconnectionsheet.h"
#include "advancedsettingssheet.h"
#include "dialoghelperwidget.h"
#include "internetaccesspointeditorinterface.h"
#include <MLocale>
#include <MWidget>

namespace ConnUi {

NewConnectionSheet::NewConnectionSheet(InternetAccessPoint iap, InternetAccessPointEditorInterface *editor)
    : accessPoint(iap),
      editor(editor),
      editorWidget(0)
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_create_new"));
    setAcceptLabel(qtTrId("qtn_comm_save"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    initWidget();
    connect(editor, SIGNAL(advancedSettingsActivated()), this, SLOT(advancedSettingsActivated()));
    connect(editor, SIGNAL(mandatoryValuesProvidedChanged(bool)), this, SLOT(setAcceptEnabled(bool)));
    setAcceptEnabled(editor->mandatoryValuesProvided());
}

NewConnectionSheet::~NewConnectionSheet()
{
}

void NewConnectionSheet::initWidget()
{
    if (!editor) {
        return;
    }
    if (editorWidget) {
        editorWidget->close();
    }
    editorWidget = editor->editorWidget(this);
    setContent(new DialogHelperWidget(editorWidget));
}

void NewConnectionSheet::accept()
{
    InternetAccessPointEditorInterface::ValidationResult result = editor->validate(false, true);
    if (result == InternetAccessPointEditorInterface::CannotSave) {
        return;
    } else if (result == InternetAccessPointEditorInterface::Invalid) {
        return;
    }
    editor->saveChanges();
    accessPoint.setProperty("temporary", false);
    SimpleSheet::accept();
    disappear();
}

void NewConnectionSheet::reject()
{
    accessPoint.deleteConfiguration();
    SimpleSheet::reject();
    disappear();
}

void NewConnectionSheet::advancedSettingsActivated()
{
    editor->saveChanges();
    AdvancedSettingsSheet *sheet = new AdvancedSettingsSheet(accessPoint, editor);
    sheet->appear(MSceneWindow::DestroyWhenDone);
}

}
