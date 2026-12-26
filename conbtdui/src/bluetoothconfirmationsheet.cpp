#include "bluetoothconfirmationsheet.h"
#include "bluetoothcodepanel.h"
#include "bluetoothtrustpanel.h"
#include "dialoghelperwidget.h"
#include <MLayout>
#include <MLinearLayoutPolicy>

namespace ConnUi {

struct BluetoothConfirmationSheetPrivate
{
    BluetoothCodePanel *codePanel;
    BluetoothTrustPanel *trustPanel;
    QString name;
    bool showCode;
};

BluetoothConfirmationSheet::BluetoothConfirmationSheet(QString name, unsigned int code, bool showCode)
    : d_ptr(new BluetoothConfirmationSheetPrivate)
{
    Q_D(BluetoothConfirmationSheet);
    setStyleName("Inverted");
    d->showCode = showCode;
    d->name = name;
    if (d->showCode) {
        d->codePanel = new BluetoothCodePanel(code);
    } else {
        d->codePanel = 0;
    }
    setTitle(qtTrId("qtn_conn_bt_pair_with").arg(name));
    setAcceptLabel(qtTrId("qtn_conn_bt_confirm"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    createContent();
}

BluetoothConfirmationSheet::~BluetoothConfirmationSheet()
{
    delete d_ptr;
}

void BluetoothConfirmationSheet::createContent()
{
    Q_D(BluetoothConfirmationSheet);
    MWidget *content = new MWidget;
    d->trustPanel = new BluetoothTrustPanel(true);
    MLayout *layout = new MLayout;
    content->setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setContentsMargins(0, 0, 0, 0);
    policy->setSpacing(0);
    if (d->codePanel) {
        policy->addItem(d->codePanel);
    }
    policy->addItem(d->trustPanel);
    setContent(new DialogHelperWidget(content));
}

bool BluetoothConfirmationSheet::isTrusted() const
{
    return d_ptr->trustPanel->isTrusted();
}

}
