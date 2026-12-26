#include "applicationtracker.h"
#include <QtDBus>

namespace ConnUi {

ApplicationTracker::ApplicationTracker(QObject *parent)
    : QObject(parent),
      interface(new QDBusInterface("org.freedesktop.ohm", "/com/nokia/ApplicationTracker",
                                   "com.nokia.ApplicationTracker", QDBusConnection::systemBus())),
      foregroundPid(0)
{
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "CurrentActiveApplication", "sssu", this,
                                    SLOT(notify(const QString&, const QString&, const QString&, uint)));
    QDBusMessage reply = interface->call("Subscribe");
    if (reply.type() == QDBusMessage::ErrorMessage || reply.arguments().count() < 4) {
        qWarning("ApplicationTracker: Unable to subscribe to track applications");
    } else {
        foregroundPid = reply.arguments()[3].toUInt();
    }
}

ApplicationTracker::~ApplicationTracker()
{
    interface->call("Unsubscribe", 0);
    delete interface;
}

void ApplicationTracker::notify(const QString &binary, const QString &group, const QString &argv1, uint pid)
{
    Q_UNUSED(binary);
    Q_UNUSED(group);
    Q_UNUSED(argv1);
    foregroundPid = pid;
}

uint ApplicationTracker::currentForegroundApplicationPid() const
{
    return foregroundPid;
}

}
