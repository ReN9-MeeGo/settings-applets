#include "nfcsettingsview.h"
#include "nfcsettingsview_p.h"
#include "nfcadapter.h"
#include "nfcenabledialog.h"
#include "simplecheckboxlabel.h"
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MMessageBox>
#include <offlinemode.h>
#include <QTimer>

namespace ConnUi {

NfcSettingsView::NfcSettingsView(NfcAdapter *adapter, QGraphicsItem *parent)
    : MWidget(parent),
      d_ptr(new NfcSettingsViewPrivate(adapter, this))
{
    initWidget();
}

void NfcSettingsView::initWidget()
{
    d_ptr->button = new MButton;
    d_ptr->checkBoxLabel = new SimpleCheckBoxLabel(d_ptr->button, qtTrId("qtn_nfc_fullname"));
    d_ptr->updatePoweredStatus();
    connect(d_ptr->adapter, SIGNAL(propertyChanged(QString)), d_ptr, SLOT(adapterPropertyChanged(QString)));
    connect(d_ptr->button, SIGNAL(toggled(bool)), d_ptr, SLOT(onOffToggled(bool)));

    MButton *confirmationButton = new MButton;
    SimpleCheckBoxLabel *confirmationLabel = new SimpleCheckBoxLabel(confirmationButton, qtTrId("qtn_nfc_sett_confs"));
    confirmationButton->setChecked(d_ptr->adapter->isConfirmationEnabled());
    connect(confirmationButton, SIGNAL(toggled(bool)), d_ptr, SLOT(confirmationToggled(bool)));

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->addItem(d_ptr->checkBoxLabel);
    policy->addItem(confirmationLabel);
}

void NfcSettingsViewPrivate::statusTimeout()
{
    timer->stop();
    bool notPowered = !adapter || !adapter->isPowered();
    if (!adapter || !adapter->isValid() || (powerRequested && notPowered)) {
        showStartFailQueryDialog();
    }
    updatePoweredStatus();
}

void NfcSettingsViewPrivate::showStartFailQueryDialog()
{
    MMessageBox *dialog = new MMessageBox(qtTrId("qtn_nfc_startfail_tit"), qtTrId("qtn_nfc_fail_txt"), M::OkButton);
    dialog->appear(MSceneWindow::DestroyWhenDone);
}

NfcSettingsViewPrivate::NfcSettingsViewPrivate(NfcAdapter *adapter, NfcSettingsView *view)
    : QObject(view),
      q_ptr(view),
      adapter(adapter),
      timer(new QTimer(this)),
      powerRequested(true),
      offlineMode(new OfflineMode(this))
{
    connect(timer, SIGNAL(timeout()), this, SLOT(statusTimeout()));
    connect(adapter, SIGNAL(adapterValid()), this, SLOT(updatePoweredStatus()));
    connect(adapter, SIGNAL(adapterInvalid()), this, SLOT(updatePoweredStatus()));
}

NfcSettingsViewPrivate::~NfcSettingsViewPrivate()
{
}

void NfcSettingsViewPrivate::adapterPropertyChanged(const QString &property)
{
    if (property == "powered") {
        if (adapter->isPowered() && timer->isActive()) {
            timer->stop();
        }
        updatePoweredStatus();
    }
}

void NfcSettingsViewPrivate::updatePoweredStatus()
{
    checkBoxLabel->setShowProgressIndicator(false);
    bool powered = adapter && adapter->isPowered();
    if (button->isChecked() != powered) {
        button->setChecked(powered);
    }
}

void NfcSettingsViewPrivate::onOffToggled(bool checked)
{
    if (!adapter || adapter->isPowered() == checked) {
        return;
    }
    if (checked && offlineMode->currentStatus() == OfflineMode::On) {
        NfcEnableDialog *dialog = new NfcEnableDialog;
        connect(dialog, SIGNAL(finished(int)), this, SLOT(offlineQueryfinished(int)));
        dialog->appear();
        return;
    }
    powerRequested = checked;
    adapter->setPowered(checked);
    if (powerRequested) {
        checkBoxLabel->setShowProgressIndicator(true);
        timer->start(20000);
    }
}

void NfcSettingsViewPrivate::offlineQueryfinished(int result)
{
    if (result == M::CancelButton) {
        button->setChecked(false);
    } else {
        powerRequested = true;
        adapter->setPowered(true);
        checkBoxLabel->setShowProgressIndicator(true);
        timer->start(20000);
    }
    qobject_cast<MDialog *>(sender())->deleteLater();
}

void NfcSettingsViewPrivate::confirmationToggled(bool checked)
{
    if (adapter) {
        adapter->setConfirmationEnabled(checked);
    }
}

NfcSettingsView::~NfcSettingsView()
{
}

}
