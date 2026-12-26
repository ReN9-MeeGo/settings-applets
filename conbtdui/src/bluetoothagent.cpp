#include "bluetoothagent.h"
#include "bluetoothagent_p.h"
#include <QDBusConnection>

namespace ConnUi {

BluetoothAgent::BluetoothAgent(QObject *parent)
    : QObject(parent),
      d_ptr(new BluetoothAgentPrivate(this))
{
    QDBusConnection::systemBus().registerObject(path(), this);
}

BluetoothDevice BluetoothAgentPrivate::addPendingRequest(RequestType type, const QDBusObjectPath &path,
                                                         const QDBusMessage &message)
{
    message.setDelayedReply(true);
    Request *request = new Request(type, path, message);
    requests.append(request);
    return request->device;
}

void BluetoothAgentPrivate::cancelPendingRequests()
{
    while (!requests.isEmpty()) {
        Request *request = requests.first();
        replyRequest(request->type, request->device, QVariant(), "org.bluez.Error.Canceled");
    }
    if (modeChangeMessage) {
        replyModeConfirmationMessage("org.bluez.Error.Canceled");
    }
}

void BluetoothAgent::providePinCode(const BluetoothDevice &device, const QString &code)
{
    Q_D(BluetoothAgent);
    d->replyRequest(BluetoothAgentPrivate::PinCodeRequest, device, code, "");
}

void BluetoothAgent::providePasskey(const BluetoothDevice &device, uint passkey)
{
    Q_D(BluetoothAgent);
    d->replyRequest(BluetoothAgentPrivate::PasskeyRequest, device, passkey, "");
}

void BluetoothAgent::confirmPasskey(const BluetoothDevice &device)
{
    Q_D(BluetoothAgent);
    d->replyRequest(BluetoothAgentPrivate::ConfirmationRequest, device, QVariant(), "");
}

void BluetoothAgent::authorizeDevice(const BluetoothDevice &device)
{
    Q_D(BluetoothAgent);
    d->replyRequest(BluetoothAgentPrivate::AuthorizationRequest, device, QVariant(), "");
}

void BluetoothAgent::rejectDevice(const BluetoothDevice &device)
{
    Q_D(BluetoothAgent);
    d->replyRequest(BluetoothAgentPrivate::AnyRequest, device, QVariant(), "org.bluez.Error.Rejected");
}

void BluetoothAgentPrivate::replyRequest(RequestType type, const BluetoothDevice &device, const QVariant &value,
                                         const QString &error)
{
    Request *request = 0;
    foreach (Request *pending, requests) {
        if ((type == AnyRequest || pending->type == type) && pending->device == device) {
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

void BluetoothAgent::confirmModeChange()
{
    Q_D(BluetoothAgent);
    d->replyModeConfirmationMessage("");
}

void BluetoothAgent::rejectModeChange()
{
    Q_D(BluetoothAgent);
    d->replyModeConfirmationMessage("org.bluez.Error.Rejected");
}

void BluetoothAgentPrivate::replyModeConfirmationMessage(const QString &error)
{
    if (!modeChangeMessage) {
        qWarning("No pending mode change request to reply");
        return;
    }
    if (!error.isEmpty()) {
        QDBusMessage reply = modeChangeMessage->createErrorReply(error, "");
        QDBusConnection::systemBus().send(reply);
    } else {
        QDBusMessage reply = modeChangeMessage->createReply();
        QDBusConnection::systemBus().send(reply);
    }
    delete modeChangeMessage;
    modeChangeMessage = 0;
}

BluetoothAgent::~BluetoothAgent()
{
    delete d_ptr;
    d_ptr = 0;
}

bool BluetoothAgent::agentCalled() const
{
    return d_ptr->inUse;
}

QString BluetoothAgent::path() const
{
    return d_ptr->path;
}

}
