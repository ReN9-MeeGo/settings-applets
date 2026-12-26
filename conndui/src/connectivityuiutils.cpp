#include "connectivityuiutils.h"
#include <QtDBus>

namespace ConnUi {

ConnectivityUIUtils::ConnectivityUIUtils()
{
}

ConnectivityUIUtils::~ConnectivityUIUtils()
{
}

void ConnectivityUIUtils::unblankDisplay()
{
    unblankDisplay(0, 0, 0, -1);
}

void ConnectivityUIUtils::unblankDisplay(QObject *receiver, const char *returnMethod, const char *errorMethod,
                                         int timeout)
{
    if (!receiver || !returnMethod || !errorMethod) {
        QDBusConnection::systemBus().send(
            QDBusMessage::createMethodCall("com.nokia.mce", "/com/nokia/mce", "com.nokia.mce.request",
                                           "req_display_state_on"));
    } else {
        QDBusConnection::systemBus().callWithCallback(
            QDBusMessage::createMethodCall("com.nokia.mce", "/com/nokia/mce", "com.nokia.mce.request",
                                           "req_display_state_on"),
            receiver, returnMethod, errorMethod, timeout);
    }
}

void ConnectivityUIUtils::unlockScreen()
{
    QDBusMessage message = QDBusMessage::createMethodCall("com.nokia.mce", "/com/nokia/mce", "com.nokia.mce.request",
                                                          "req_tklock_mode_change");
    message << "unlocked";
    QDBusConnection::systemBus().send(message);
}

}
