#include "offlinemode.h"
#include "offlinemode_p.h"
#include <MLocale>
#include <MMessageBox>

namespace ConnUi {

static int instanceCount = 0;
static OfflineModePrivate *instance = 0;

OfflineMode::~OfflineMode()
{
    d_ptr->clients.removeAll(this);
    if (--instanceCount <= 0) {
        if (instance) {
            delete instance;
            instance = 0;
        }
        instanceCount = 0;
    }
    d_ptr = 0;
}

OfflineMode::OfflineMode(QObject *parent)
    : QObject(parent),
      d_ptr(instance)
{
    if (!d_ptr) {
        instanceCount = 1;
        instance = new OfflineModePrivate;
        d_ptr = instance;
    } else {
        instanceCount++;
    }
    d_ptr->clients.append(this);
    emit status(d_ptr->radio.enabled());
}

bool OfflineMode::requestExit()
{
    if (currentStatus() == Off) {
        return true;
    }
    MMessageBox dialog(qtTrId("qtn_offl_exiting"), M::YesButton | M::NoButton);
    dialog.setSystem(true);
    dialog.exec();
    if (dialog.result() == M::OkButton) {
        set(false);
        return true;
    }
    return false;
}

void OfflineModePrivate::radioEnabledChanged(bool enabled)
{
    if (dialog && (dialog->sceneWindowState() == MSceneWindow::Appearing
                   || dialog->sceneWindowState() == MSceneWindow::Appeared)) {
        if (!enabled) {
            return;
        }
        dialog->dismiss();
    }
    foreach (OfflineMode *client, clients) {
        emit client->status(!enabled);
    }
}

void OfflineMode::set(bool enabled)
{
    d_ptr->radio.setEnabled(!enabled);
}

OfflineMode::Status OfflineMode::currentStatus() const
{
    return d_ptr->radio.enabled() ? Off : On;
}

void OfflineMode::requestExitAsync()
{
    if (currentStatus() == Off) {
        return;
    }
    if (!d_ptr->dialog) {
        d_ptr->dialog = new MMessageBox(qtTrId("qtn_offl_exiting"), M::YesButton | M::NoButton);
        d_ptr->dialog->setSystem(true);
        connect(d_ptr->dialog, SIGNAL(finished(int)), d_ptr, SLOT(queryDialogFinished(int)));
    }
    d_ptr->dialog->appear();
}

OfflineModePrivate::OfflineModePrivate()
    : radio(RadioState::Master),
      dialog(0)
{
    MLocale locale;
    locale.installTrCatalog("offline");
    MLocale::setDefault(locale);
    connect(&radio, SIGNAL(enabledChanged(bool)), this, SLOT(radioEnabledChanged(bool)));
}

OfflineModePrivate::~OfflineModePrivate()
{
    delete dialog;
}

void OfflineModePrivate::queryDialogFinished(int status)
{
    if (status == M::OkButton) {
        radio.setEnabled(true);
    } else {
        foreach (OfflineMode *client, clients) {
            emit client->status(true);
        }
    }
}

}
