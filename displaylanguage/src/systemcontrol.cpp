#include "systemcontrol.h"
#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDebug>
#include <QFileInfo>
#include <qmdisplaystate.h>
#include <qmusbmode.h>

const char *MStartupAppName = "Meego Startup Wizard";
const char *NoRebootFile = "/tmp/LANG_NO_REBOOT";

SystemControl::SystemControl(QObject *parent) :
    QObject(parent)
{
}

SystemControl::~SystemControl()
{
}

void SystemControl::reboot()
{
    turnOffScreen();
    QDBusInterface dsme("com.nokia.dsme", "/com/nokia/dsme/request", "com.nokia.dsme.request",
                        QDBusConnection::systemBus());
    dsme.call("req_reboot");
}

void SystemControl::turnOffScreen()
{
    MeeGo::QmDisplayState display;
    if (!display.set(MeeGo::QmDisplayState::Off)) {
        qWarning() << "Turning off the display failed";
    }
}

bool SystemControl::isUsbConnected()
{
    MeeGo::QmUSBMode usb;
    MeeGo::QmUSBMode::Mode mode = usb.getMode();
    qDebug() << "usbmode" << mode;
    return mode == MeeGo::QmUSBMode::MassStorage;
}

bool SystemControl::needToRebootAfterLanguageChange()
{
    if (QCoreApplication::applicationName() == MStartupAppName) {
        return false;
    }
    QFileInfo noReboot(NoRebootFile);
    return !noReboot.exists();
}
