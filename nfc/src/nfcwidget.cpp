#include "nfcwidget.h"
#include "nfcsettingsview.h"
#include "dialoghelperwidget.h"
#include "headerpanel.h"
#include <QGraphicsLinearLayout>

namespace ConnUi {

NfcWidget::NfcWidget(NfcAdapter *adapter, QGraphicsWidget *parent)
    : DcpWidget(parent)
{
    initWidget(adapter);
}

NfcWidget::~NfcWidget()
{
}

void NfcWidget::initWidget(NfcAdapter *adapter)
{
    NfcSettingsView *view = new NfcSettingsView(adapter, this);
    HeaderPanel *header = new HeaderPanel(qtTrId("qtn_nfc_appname"));

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    setLayout(layout);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(new DialogHelperWidget(header));
    layout->addItem(new DialogHelperWidget(view));
    layout->addStretch();
}

QString NfcWidget::title() const
{
    return qtTrId("qtn_nfc_appname");
}

}
