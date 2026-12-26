#include "settingsinterface.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDebug>

const QString SettingsInterface::dbusService = "com.nokia.positioningd.settings";
const QString SettingsInterface::dbusPath = "/com/nokia/positioningd/settings";
const QString SettingsInterface::dbusIface = "com.nokia.location.settings";

SettingsInterface::SettingsInterface()
{
    if (!QDBusConnection::sessionBus().isConnected())
        qWarning() << "Could not connect to session bus!";

    m_interface = new QDBusInterface(dbusService, dbusPath, dbusIface, QDBusConnection::sessionBus());
    if (!m_interface->isValid())
        qWarning() << "Could not connect to positioningd dbus interface!";

    QDBusConnection::sessionBus().connect(dbusService, dbusPath, dbusIface, "valueChanged",
                                          this, SLOT(settingsChanged(QString)));
}

bool SettingsInterface::setValue(QString key, QVariant value)
{
    QDBusReply<bool> reply = m_interface->call("setSetting", key, QVariant::fromValue(QDBusVariant(value)));
    if (reply.isValid() && reply.value())
        return true;

    qDebug() << "Error saving settings:" << reply.error().message();
    return false;
}

QVariant SettingsInterface::getValue(QString key)
{
    QDBusReply<QVariant> reply = m_interface->call("getSetting", key);
    if (reply.isValid())
        return reply.value();

    qWarning() << "Failed to read settings:" << reply.error().message();
    return 0;
}

void SettingsInterface::settingsChanged(QString key)
{
    emit valueChanged(key);
}

SettingsInterface::~SettingsInterface()
{
}
