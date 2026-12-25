#ifndef HAPTICS_H
#define HAPTICS_H

#include <MApplication>
#include <MNGFClient>
#include <MWidget>
#include <MWindow>
#include "debug.h"
#include "events.h"

class Haptics
{
public:
    static quint32 playEvent(MWidget *widget)
    {
        TRACE;
        return playEvent(widget, EventWarningSound, EventWarningStrong);
    }

    // plays event when the user can see the widget, else hiddenEvent
    static quint32 playEvent(MWidget *widget, const QString &event, const QString &hiddenEvent)
    {
        TRACE << (widget ? widget->metaObject()->className() : "NULL") << event << hiddenEvent;
        if (MApplication::instance()->activeWindow()) {
            TRACE << MApplication::instance()->activeWindow()->isInSwitcher();
            if (!MApplication::instance()->activeWindow()->isInSwitcher() && widget) {
                TRACE << widget->isOnDisplay() << widget->isVisible();
                if (widget->isOnDisplay() && widget->isVisible())
                    return playEvent(event);
            }
        }
        TRACE << "widget not visible";
        return playEvent(hiddenEvent);
    }

    static quint32 playEvent(const QString &event)
    {
        TRACE << event;
        MNGFClient *client = new MNGFClient(0);
        quint32 id = client->playEvent(event);
        delete client;
        return id;
    }
};

#endif
