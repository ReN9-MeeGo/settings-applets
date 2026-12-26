#ifndef BLUETOOTHAGENT_P_H
#define BLUETOOTHAGENT_P_H

#include <QDBusAbstractAdaptor>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QList>
#include <QString>
#include <QVariant>

#include "bluetoothagent.h"
#include "bluetoothdevice.h"

namespace ConnUi {

// The agent object that BlueZ calls. The slots have the names of the org.bluez.Agent methods.
class BluetoothAgentPrivate : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.bluez.Agent")

public:
    // the names of the values are guesses
    enum RequestType { PinCodeRequest, PasskeyRequest, ConfirmationRequest, AuthorizationRequest, AnyRequest };
    struct Request
    {
        Request(RequestType type, const QDBusObjectPath &path, const QDBusMessage &message)
            : type(type), device(path), message(message) {}

        RequestType type;           // 0x0
        BluetoothDevice device;     // 0x4
        QDBusMessage message;       // 0x10
    };

    BluetoothAgentPrivate(BluetoothAgent *agent)
        : QDBusAbstractAdaptor(agent),
          agent(agent),
          modeChangeMessage(0),
          inUse(false)
    {
        static int adapterNbr = 0;
        path = QString("/com/nokia/btAgent/%1").arg(adapterNbr);
        adapterNbr++;
    }

    virtual ~BluetoothAgentPrivate() { cancelPendingRequests(); }

    BluetoothDevice addPendingRequest(BluetoothAgentPrivate::RequestType, const QDBusObjectPath &, const QDBusMessage &);
    void cancelPendingRequests();
    void replyRequest(BluetoothAgentPrivate::RequestType, const BluetoothDevice &, const QVariant &, const QString &);
    void replyModeConfirmationMessage(const QString &);

public slots:
    void Release()
    {
        agent->release();
        cancelPendingRequests();
    }

    void Cancel()
    {
        agent->cancel();
        cancelPendingRequests();
    }

    QString RequestPinCode(QDBusObjectPath objPath, const QDBusMessage &dbusMessage)
    {
        inUse = true;
        BluetoothDevice device = addPendingRequest(PinCodeRequest, objPath, dbusMessage);
        agent->pinCodeRequested(device);
        return QString();
    }

    uint RequestPasskey(QDBusObjectPath objPath, const QDBusMessage &dbusMessage)
    {
        inUse = true;
        BluetoothDevice device = addPendingRequest(PasskeyRequest, objPath, dbusMessage);
        agent->passkeyRequested(device);
        return 0;
    }

    void DisplayPasskey(QDBusObjectPath objPath, uint passkey, uchar entered)
    {
        Q_UNUSED(objPath);
        Q_UNUSED(passkey);
        Q_UNUSED(entered);
        inUse = true;
        qWarning("BluetoothAgent does not handle DisplayPasskey");
    }

    void RequestConfirmation(QDBusObjectPath objPath, uint passkey, const QDBusMessage &dbusMessage)
    {
        inUse = true;
        BluetoothDevice device = addPendingRequest(ConfirmationRequest, objPath, dbusMessage);
        agent->confirmationRequested(device, passkey);
    }

    void Authorize(QDBusObjectPath objPath, QString uuid, const QDBusMessage &dbusMessage)
    {
        BluetoothDevice device = addPendingRequest(AuthorizationRequest, objPath, dbusMessage);
        agent->authorizationRequested(device, uuid);
    }

    void ConfirmModeChange(QString mode, const QDBusMessage &dbusMessage)
    {
        if (modeChangeMessage)
            replyModeConfirmationMessage("org.bluez.Error.Canceled");
        dbusMessage.setDelayedReply(true);
        modeChangeMessage = new QDBusMessage(dbusMessage);
        agent->modeChangeConfirmationRequested(mode);
    }

public:
    BluetoothAgent *agent;               // 0x8
    QList<Request *> requests;           // 0xc
    QDBusMessage *modeChangeMessage;     // 0x10
    bool inUse;                          // 0x14
    QString path;                        // 0x18
};

}

#endif
