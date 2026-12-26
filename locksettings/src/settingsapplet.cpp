#include "settingsapplet.h"
#include "remoteplugininterface.h"
#include "settingsbrief.h"
#include "settingswidget.h"
#include <MAction>
#include <MLibrary>
#include <QDir>
#include <QPluginLoader>
#include <QtPlugin>

M_LIBRARY

static const QLatin1String PluginPath("/usr/lib/devicelock/settings/");

// NONMATCHING: registers and one mov less, bisim says equal
void SettingsApplet::init()
{
    if (!m_plugins.isEmpty())
        return;

    QDir dir(PluginPath);
    foreach (const QString &file, dir.entryList(QDir::Files, QDir::Name)) {
        QString path = dir.absoluteFilePath(file);
        QPluginLoader loader(path);
        QObject *instance = loader.instance();
        if (instance) {
            RemotePluginInterface *plugin = qobject_cast<RemotePluginInterface *>(instance);
            if (plugin && plugin->isAvailable())
                m_plugins.append(plugin);
            else
                loader.unload();
        }
    }
}

SettingsApplet::~SettingsApplet()
{
}

DcpStylableWidget *SettingsApplet::constructStylableWidget(int)
{
    if (!m_widget)
        m_widget = new SettingsWidget(m_plugins);
    return m_widget;
}

DcpBrief *SettingsApplet::constructBrief(int)
{
    return new SettingsBrief();
}

QVector<MAction *> SettingsApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

Q_EXPORT_PLUGIN2(locksettingsui, SettingsApplet)
