#ifndef SIMPLENOTIFICATION_P_H
#define SIMPLENOTIFICATION_P_H

#include <QDBusAbstractAdaptor>
#include <QObject>
#include <QSet>
#include <QSharedData>

class MNotification;
class MRemoteAction;
class QTimerEvent;

namespace ConnUi {

class SimpleNotification;

class SimpleNotificationPrivate : public QObject, public QSharedData    // sizeof 0x20
{
    Q_OBJECT

public:
    SimpleNotificationPrivate(const QString &eventType, const QString &summary, const QString &body,
                              const QString &imageName);
    virtual ~SimpleNotificationPrivate();

public slots:
    void activate();

protected:
    virtual void timerEvent(QTimerEvent *event);

public:
    QSet<SimpleNotification *> notifications;    // 0xc
    MNotification *notification;    // 0x10
    MRemoteAction *action;    // 0x14
    int timeout;    // 0x18
    int timerId;    // 0x1c
};

// The remote action of the notification comes in here.
class SimpleNotificationDBusAdaptor : public QDBusAbstractAdaptor    // sizeof 0xc
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.SimpleNotificationCallback")

public:
    explicit SimpleNotificationDBusAdaptor(SimpleNotificationPrivate *notification)
        : QDBusAbstractAdaptor(notification), notification(notification) {}

public slots:
    void activate() { notification->activate(); }

private:
    SimpleNotificationPrivate *notification;    // 0x8
};

}

#endif
