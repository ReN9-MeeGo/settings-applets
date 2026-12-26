#include "advancedsettingssheet.h"
#include "dialoghelperwidget.h"
#include "internetaccesspointeditorinterface.h"
#include "internetaddresseditorwidget.h"
#include "proxyeditorwidget.h"
#include <MLocale>
#include <MMessageBox>
#include <MWidget>
#include <QGraphicsLinearLayout>

namespace ConnUi {

AdvancedSettingsSheet::AdvancedSettingsSheet(const InternetAccessPoint &iap,
                                             InternetAccessPointEditorInterface *editor)
    : accessPoint(iap),
      editor(editor),
      proxyEditor(0),
      addressEditor(0)
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_advanced"));
    setAcceptLabel(qtTrId("qtn_comm_command_done"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    initWidget();
}

AdvancedSettingsSheet::~AdvancedSettingsSheet()
{
}

void AdvancedSettingsSheet::initWidget()
{
    if (!editor) {
        return;
    }
    MWidget *content = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, content);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    proxyEditor = new ProxyEditorWidget(accessPoint);
    layout->addItem(proxyEditor);
    addressEditor = new InternetAddressEditorWidget(accessPoint);
    layout->addItem(addressEditor);
    QList<MWidget *> widgets = editor->advancedSettingsEditorWidgets(this);
    foreach (MWidget *widget, widgets) {
        layout->addItem(widget);
    }
    setContent(new DialogHelperWidget(content));
}

void AdvancedSettingsSheet::accept()
{
    if (editor) {
        if (!validateSettings()) {
            return;
        }
        if (proxyEditor) {
            accessPoint.setProperties(proxyEditor->properties());
        }
        if (addressEditor) {
            accessPoint.setProperties(addressEditor->properties());
        }
        editor->saveChanges();
    }
    SimpleSheet::accept();
    disappear();
}

void AdvancedSettingsSheet::reject()
{
    SimpleSheet::reject();
    disappear();
}

bool AdvancedSettingsSheet::validateSettings()
{
    InternetAccessPointEditorInterface::ValidationResult result = editor->validateAdvancedSettings(false);
    if (result == InternetAccessPointEditorInterface::CannotSave) {
        MMessageBox messageBox(qtTrId("qtn_conn_error_cant_save"), qtTrId("qtn_conn_error_cant_save_info"),
                               M::YesButton | M::NoButton);
        messageBox.exec();
        if (messageBox.result() == M::OkButton || messageBox.result() == M::YesButton) {
            reject();
        }
        return false;
    } else if (result == InternetAccessPointEditorInterface::Invalid) {
        return false;
    }
    if (addressEditor) {
        return addressEditor->isValid();
    }
    return true;
}

}
