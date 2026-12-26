#include "nfcagent.h"
#include "nfcagent_p.h"
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMetaType>

using namespace ConnUi;

Q_DECLARE_METATYPE(NdefMessageHandler)
Q_DECLARE_METATYPE(NdefMessageHandlerList)

QDBusArgument &operator<<(QDBusArgument &argument, const NdefMessageHandler &handler)
{
    argument.beginStructure();
    argument << handler.busType();
    argument << handler.service();
    argument << handler.path();
    argument << handler.applicationId();
    argument.endStructure();
    return argument;
}

const QDBusArgument &operator>>(const QDBusArgument &argument, NdefMessageHandler &handler)
{
    QString busType;
    QString service;
    QDBusObjectPath path;
    QString applicationId;
    argument.beginStructure();
    argument >> busType;
    argument >> service;
    argument >> path;
    argument >> applicationId;
    argument.endStructure();
    handler = NdefMessageHandler(applicationId, busType, service, path);
    return argument;
}

namespace ConnUi {

NfcAgent::NfcAgent(QObject *parent)
    : QObject(parent),
      d_ptr(new NfcAgentPrivate(this))
{
    qDBusRegisterMetaType<NdefMessageHandler>();
    qDBusRegisterMetaType<NdefMessageHandlerList>();
    QDBusConnection::systemBus().registerObject(path(), this);
}

void NfcAgent::btPairingRequestGranted(const QDBusObjectPath &target)
{
    d_ptr->replyRequest(NfcAgentPrivate::PairingRequest, QVariant(target.path()), QVariant(), "");
}

void NfcAgent::btConnectionRequestGranted(const QDBusObjectPath &target)
{
    d_ptr->replyRequest(NfcAgentPrivate::ConnectionRequest, QVariant(target.path()), QVariant(), "");
}

void NfcAgent::btDisconnectionRequestGranted(const QDBusObjectPath &target)
{
    d_ptr->replyRequest(NfcAgentPrivate::DisconnectionRequest, QVariant(target.path()), QVariant(), "");
}

void NfcAgent::dataDeliveryGranted(const QDBusObjectPath &target)
{
    d_ptr->replyRequest(NfcAgentPrivate::DataDeliveryRequest, QVariant(target.path()), QVariant(), "");
}

void NfcAgent::rejectDevice(const QDBusObjectPath &target)
{
    replyError(target, "com.nokia.nfc.UIAgent.Rejected");
}

void NfcAgent::replyError(const QDBusObjectPath &target, const QString &error)
{
    d_ptr->replyRequest(NfcAgentPrivate::AnyRequest, target.path(), QVariant(), error);
}

void NfcAgent::acceptSharing(const QVariant &info)
{
    d_ptr->replyRequest(NfcAgentPrivate::SharingRequest, info, QVariant(), "");
}

void NfcAgent::rejectSharing(const QVariant &info)
{
    d_ptr->replyRequest(NfcAgentPrivate::SharingRequest, info, QVariant(), "com.nokia.nfc.UIAgent.Rejected");
}

void NfcAgentPrivate::cancelPendingRequests()
{
    while (!requests.isEmpty()) {
        Request *request = requests.first();
        replyRequest(request->type, request->key, QVariant(), "com.nokia.nfc.UIAgent.Canceled");
    }
}

void NfcAgentPrivate::replyRequest(RequestType type, const QVariant &key, const QVariant &value, const QString &error)
{
    Request *request = 0;
    foreach (Request *pending, requests) {
        if ((type == AnyRequest || pending->type == type) && pending->key == key) {
            request = pending;
            break;
        }
    }
    if (!request) {
        qWarning("No request for agent request type %d", type);
        return;
    }
    requests.removeAll(request);
    if (!error.isEmpty()) {
        QDBusMessage reply = request->message.createErrorReply(error, "");
        QDBusConnection::systemBus().send(reply);
    } else {
        QDBusMessage reply = request->message.createReply();
        if (value.isValid()) {
            reply << value;
        }
        QDBusConnection::systemBus().send(reply);
    }
    delete request;
}

void NfcAgentPrivate::addPendingRequest(RequestType type, const QVariant &key, const QDBusMessage &message)
{
    message.setDelayedReply(true);
    Request *request = new Request(type, key, message);
    requests.append(request);
}

NfcAgent::~NfcAgent()
{
    delete d_ptr;
    d_ptr = 0;
}

QString NfcAgent::path() const
{
    return d_ptr->path;
}

}
