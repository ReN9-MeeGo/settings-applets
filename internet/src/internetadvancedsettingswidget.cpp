#include "internetadvancedsettingswidget.h"
#include "dialoghelperwidget.h"
#include "internetaccesspointeditorinterface.h"
#include "internetaddresseditorwidget.h"
#include "proxyeditorwidget.h"
#include "simpleinputhandler.h"
#include <MLabel>
#include <MMessageBox>
#include <MWidget>
#include <QGraphicsLinearLayout>

namespace ConnUi {

InternetAdvancedSettingsWidget::InternetAdvancedSettingsWidget(const InternetAccessPoint &iap,
                                                               InternetAccessPointEditorInterface *editor)
    : accessPoint(iap),
      editor(editor),
      proxyEditor(0),
      addressEditor(0)
{
    initWidget();
}

InternetAdvancedSettingsWidget::~InternetAdvancedSettingsWidget()
{
}

void InternetAdvancedSettingsWidget::initWidget()
{
    new SimpleInputHandler(this);
    if (!editor) {
        return;
    }
    MWidget *content = new MWidget;
    QGraphicsLinearLayout *contentLayout = new QGraphicsLinearLayout(Qt::Vertical, content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    MLabel *header = new MLabel(qtTrId("qtn_conn_advanced"));
    header->setStyleName("CommonHeader");
    contentLayout->addItem(header);

    proxyEditor = new ProxyEditorWidget(accessPoint);
    contentLayout->addItem(proxyEditor);
    addressEditor = new InternetAddressEditorWidget(accessPoint);
    contentLayout->addItem(addressEditor);
    QList<MWidget *> widgets = editor->advancedSettingsEditorWidgets(this);
    foreach (MWidget *widget, widgets) {
        contentLayout->addItem(widget);
    }
    contentLayout->addStretch();

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(new DialogHelperWidget(content));
}

bool InternetAdvancedSettingsWidget::back()
{
    if (!editor) {
        return DcpWidget::back();
    }
    InternetAccessPointEditorInterface::ValidationResult result = editor->validateAdvancedSettings(false);
    if (result == InternetAccessPointEditorInterface::CannotSave) {
        MMessageBox messageBox(qtTrId("qtn_conn_error_cant_save"), qtTrId("qtn_conn_error_cant_save_info"),
                               M::YesButton | M::NoButton);
        messageBox.exec();
        if (messageBox.result() == M::CancelButton || messageBox.result() == M::NoButton) {
            return false;
        }
        return DcpWidget::back();
    } else if (result == InternetAccessPointEditorInterface::Invalid) {
        return false;
    }
    if (addressEditor) {
        if (!addressEditor->isValid()) {
            return false;
        }
        accessPoint.setProperties(addressEditor->properties());
    }
    if (proxyEditor) {
        accessPoint.setProperties(proxyEditor->properties());
    }
    editor->saveChanges();
    return DcpWidget::back();
}

}
