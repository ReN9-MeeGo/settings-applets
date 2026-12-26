#include "ndefmessagehandler.h"
#include "applicationtracker.h"
#include <QtDBus>

namespace ConnUi {

int NdefMessageHandlerPrivate::refCount = 0;
ApplicationTracker *NdefMessageHandlerPrivate::applicationTracker = 0;

NdefMessageHandlerPrivate::~NdefMessageHandlerPrivate()
{
    refCount--;
    if (refCount <= 0) {
        refCount = 0;
        delete applicationTracker;
        applicationTracker = 0;
    }
}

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

bool NdefMessageHandler::isRunningOnForeground() const
{
    QDBusConnectionInterface *bus = (d_ptr->busType == "system" ? QDBusConnection::systemBus()
                                                                : QDBusConnection::sessionBus()).interface();
    QDBusReply<uint> reply = bus->servicePid(d_ptr->service);
    return reply.isValid() && d_ptr->applicationTracker->currentForegroundApplicationPid() == reply.value();
}

void NdefMessageHandler::forwardData(const QDBusObjectPath &target, const QByteArray &data)
{
    QDBusInterface handler(d_ptr->service, d_ptr->path.path(), "com.nokia.nfc.NDEFHandler",
                           d_ptr->busType == "system" ? QDBusConnection::systemBus() : QDBusConnection::sessionBus());
    QDBusReply<void> reply = handler.call("NDEFData", qVariantFromValue(target), data);
    if (!reply.isValid()) {
        QDBusError error = reply.error();
        qWarning("NfcAgentTagReadRequest: Calling NDEFData() for the handler fails: %s %s",
                 error.name().toUtf8().constData(), error.message().toUtf8().constData());
    }
    if (!(d_ptr->busType == "system")) {
        // bring the application to the front
        QDBusInterface application(d_ptr->service, "/org/maemo/m", "com.nokia.MApplicationIf",
                                   QDBusConnection::sessionBus());
        application.call(QDBus::NoBlock, "launch");
    }
}

bool NdefMessageHandler::operator==(const NdefMessageHandler &other) const
{
    return d_ptr->busType == other.d_ptr->busType && d_ptr->service == other.d_ptr->service
           && d_ptr->path.path() == other.d_ptr->path.path();
}

NdefMessageHandler &NdefMessageHandler::operator=(const NdefMessageHandler &other)
{
    d_ptr->busType = other.d_ptr->busType;
    d_ptr->service = other.d_ptr->service;
    d_ptr->path = other.d_ptr->path;
    d_ptr->applicationId = other.d_ptr->applicationId;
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
