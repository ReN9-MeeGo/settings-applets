#ifndef SIMPLENOTIFICATION_P_H
#define SIMPLENOTIFICATION_P_H

// Draft: the members of SimpleNotificationPrivate are not known yet.

#include <QDBusAbstractAdaptor>
#include <QObject>
#include <QSharedData>

class QTimerEvent;

namespace ConnUi {

class SimpleNotificationPrivate : public QObject, public QSharedData
{
    Q_OBJECT

public:
    virtual ~SimpleNotificationPrivate();

public slots:
    void activate();

protected:
    virtual void timerEvent(QTimerEvent *event);
};

// The remote action of the notification comes in here.
class SimpleNotificationDBusAdaptor : public QDBusAbstractAdaptor    // sizeof 0xc
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.SimpleNotificationCallback")

public:
    explicit SimpleNotificationDBusAdaptor(SimpleNotificationPrivate *notification);

public slots:
    void activate() { notification->activate(); }

private:
    SimpleNotificationPrivate *notification;    // 0x8
};

}

#endif
