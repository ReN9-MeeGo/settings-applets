#ifndef REMOTEPLUGININTERFACE_H
#define REMOTEPLUGININTERFACE_H

#include <QObject>

class QGraphicsLayoutItem;

// Plugin in /usr/lib/devicelock/settings. The names of the two functions are guesses.
class RemotePluginInterface : public QObject
{
public:
    virtual bool isAvailable() = 0;
    virtual QGraphicsLayoutItem *item() = 0;
};

Q_DECLARE_INTERFACE(RemotePluginInterface, "com.nokia.devicelock.settingsui.RemotePluginInterface/1.0")

#endif
