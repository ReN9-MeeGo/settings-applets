#include "ndefmessagehandler.h"
#include "applicationtracker.h"
#include <QtDBus>

namespace ConnUi {

class NdefMessageHandlerPrivate    // sizeof 0x14
{

public:
    NdefMessageHandlerPrivate()
    {
        if (refCount == 0)
            applicationTracker = new ApplicationTracker(0);
        refCount++;
    }
    virtual ~NdefMessageHandlerPrivate()
    {
        refCount--;
        if (refCount <= 0) {
            refCount = 0;
            delete applicationTracker;
            applicationTracker = 0;
        }
    }

    static int refCount;
    static ApplicationTracker *applicationTracker;    // shared by all handlers

    QString busType;          // 0x4
    QString service;          // 0x8
    QDBusObjectPath path;     // 0xc
    QString applicationId;    // 0x10
};

int NdefMessageHandlerPrivate::refCount = 0;
ApplicationTracker *NdefMessageHandlerPrivate::applicationTracker = 0;

NdefMessageHandler::NdefMessageHandler(const QString &applicationId, const QString &busType, const QString &service,
                                       const QDBusObjectPath &path)
    : d_ptr(new NdefMessageHandlerPrivate)
{
    d_ptr->applicationId = applicationId;
    d_ptr->busType = busType;
    d_ptr->service = service;
    d_ptr->path = path;
}

NdefMessageHandler::NdefMessageHandler(const NdefMessageHandler &other)
    : d_ptr(new NdefMessageHandlerPrivate)
{
    *this = other;
}

// NONMATCHING: the systemBus() call stands in another place, with the test of its condition doubled.
bool NdefMessageHandler::isRunningOnForeground() const
{
    QDBusConnectionInterface *bus = (d_ptr->busType != "system" ? QDBusConnection::sessionBus()
                                                                : QDBusConnection::systemBus()).interface();
    QDBusReply<uint> reply = bus->servicePid(d_ptr->service);
    return reply.isValid() && reply.value() == d_ptr->applicationTracker->currentForegroundApplicationPid();
}

// NONMATCHING: the systemBus() call stands in another place, with the test of its condition doubled.
void NdefMessageHandler::forwardData(const QDBusObjectPath &target, const QByteArray &data)
{
    QDBusInterface handler(d_ptr->service, d_ptr->path.path(), "com.nokia.nfc.NDEFHandler",
                           d_ptr->busType != "system" ? QDBusConnection::sessionBus() : QDBusConnection::systemBus());
    QDBusReply<void> reply = handler.call("NDEFData", qVariantFromValue(target), data);
    if (!reply.isValid()) {
        QDBusError error = reply.error();
        qWarning("NfcAgentTagReadRequest: Calling NDEFData() for the handler fails: %s %s",
                 error.name().toUtf8().constData(), error.message().toUtf8().constData());
    }
    if (!(d_ptr->busType == "system")) {
        // bring the application to the front
        QDBusInterface application(d_ptr->service, QString("/org/maemo/m"), QString("com.nokia.MApplicationIf"),
                                   QDBusConnection::sessionBus());
        application.call(QDBus::NoBlock, "launch");
    }
}

bool NdefMessageHandler::operator==(const NdefMessageHandler &other) const
{
    return d_ptr->busType == other.d_ptr->busType && d_ptr->service == other.d_ptr->service
           && d_ptr->path == other.d_ptr->path;
}

NdefMessageHandler &NdefMessageHandler::operator=(const NdefMessageHandler &other)
{
    *d_ptr = *other.d_ptr;
    return *this;
}

NdefMessageHandler::NdefMessageHandler()
    : d_ptr(new NdefMessageHandlerPrivate)
{
}

NdefMessageHandler::~NdefMessageHandler()
{
    delete d_ptr;
}

QDBusObjectPath NdefMessageHandler::path() const
{
    return d_ptr->path;
}

QString NdefMessageHandler::service() const
{
    return d_ptr->service;
}

QString NdefMessageHandler::busType() const
{
    return d_ptr->busType;
}

QString NdefMessageHandler::applicationId() const
{
    return d_ptr->applicationId;
}

}
