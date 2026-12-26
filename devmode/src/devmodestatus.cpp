#include "devmodestatus.h"
#include "devmode.h"
#include <QFile>

DevModeStatus::DevModeStatus() :
    item(DevMode::gconfkey)
{
    connect(&item, SIGNAL(valueChanged()), this, SLOT(devmodeChangedSlot()));
}

void DevModeStatus::setStatus(bool enabled)
{
    item.set(enabled);
}

bool DevModeStatus::getStatus()
{
    QVariant value = item.value();
    if (value.isNull()) {
        QFile file(DevMode::pkgsfile);
        if (file.exists()) {
            setStatus(true);
            return true;
        } else {
            setStatus(false);
            return false;
        }
    }
    return value.toBool();
}

void DevModeStatus::devmodeChangedSlot()
{
    emit devmodeChanged();
}

DevModeStatus &DevModeStatus::instance()
{
    static DevModeStatus status;
    return status;
}
