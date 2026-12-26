#include "simplenotification.h"
#include "simplenotification_p.h"
#include <MNotification>
#include <MRemoteAction>
#include <QDBusConnection>
#include <QTimerEvent>
#include <QUuid>

namespace ConnUi {

SimpleNotificationPrivate::~SimpleNotificationPrivate()
{
    notification->remove();
    delete notification;
}

SimpleNotification::SimpleNotification(const QString &eventType, const QString &summary, const QString &body,
                                       const QString &imageName, QObject *parent)
    : QObject(parent),
      d_ptr(new SimpleNotificationPrivate(eventType, summary, body, imageName))
{
    d_ptr->notifications.insert(this);
}

void SimpleNotificationPrivate::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == timerId) {
        killTimer(timerId);
        timerId = 0;
        timeout = 0;
        notification->remove();
        foreach (SimpleNotification *n, notifications) {
            emit n->timeouted();
        }
    }
}

bool SimpleNotification::operator==(const SimpleNotification &other) const
{
    return d_ptr == other.d_ptr;
}

SimpleNotificationPrivate::SimpleNotificationPrivate(const QString &eventType, const QString &summary,
                                                     const QString &body, const QString &imageName)
    : timeout(0),
      timerId(0)
{
    new SimpleNotificationDBusAdaptor(this);
    QString id = QUuid::createUuid().toString();
    id = id.remove('{').remove('}').remove('-');
    QString path = "/com/nokia/SimpleNotification/" + id;
    QDBusConnection::sessionBus().registerObject(path, this);
    action = new MRemoteAction(QDBusConnection::sessionBus().baseService(), path,
                               "com.nokia.SimpleNotificationCallback", "activate", QList<QVariant>(), this);
    notification = new MNotification(eventType, summary, body);
    notification->setImage(imageName);
    notification->setAction(*action);
    notification->publish();
}

int SimpleNotification::timeout()
{
    return d_ptr->timeout;
}

SimpleNotification::SimpleNotification(const SimpleNotification &other)
    : QObject(),
      d_ptr(other.d_ptr)
{
    d_ptr->notifications.insert(this);
}

SimpleNotification::~SimpleNotification()
{
    d_ptr->notifications.remove(this);
}

void SimpleNotification::update(const QString &, const QString &summary, const QString &body,
                                const QString &imageName)
{
    d_ptr->notification->setSummary(summary);
    d_ptr->notification->setBody(body);
    d_ptr->notification->setImage(imageName);
}

bool SimpleNotification::isValid() const
{
    return d_ptr->notification->isPublished();
}

SimpleNotification &SimpleNotification::operator=(const SimpleNotification &other)
{
    d_ptr->notifications.remove(this);
    d_ptr = other.d_ptr;
    d_ptr->notifications.insert(this);
    return *this;
}

SimpleNotification *SimpleNotification::show(const QString &eventType, const QString &summary,
                                             const QString &body, const QString &imageName)
{
    SimpleNotification *notification = new SimpleNotification(eventType, summary, body, imageName);
    connect(notification, SIGNAL(activated()), notification, SLOT(deleteLater()));
    connect(notification, SIGNAL(timeouted()), notification, SLOT(deleteLater()));
    notification->setTimeout(5);
    return notification;
}

void SimpleNotificationPrivate::activate()
{
    foreach (SimpleNotification *n, notifications) {
        emit n->activated();
    }
}

void SimpleNotification::remove()
{
    d_ptr->notification->remove();
    if (d_ptr->timerId) {
        d_ptr->killTimer(d_ptr->timerId);
        d_ptr->timerId = 0;
    }
}

void SimpleNotification::setTimeout(int timeout)
{
    d_ptr->timeout = timeout;
    if (d_ptr->timerId) {
        d_ptr->killTimer(d_ptr->timerId);
        d_ptr->timerId = 0;
    }
    if (d_ptr->timeout > 0) {
        d_ptr->timerId = d_ptr->startTimer(d_ptr->timeout * 1000);
    }
}

}
