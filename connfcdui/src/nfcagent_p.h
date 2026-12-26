#ifndef NFCAGENT_P_H
#define NFCAGENT_P_H

#include <QByteArray>
#include <QDBusAbstractAdaptor>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusVariant>
#include <QList>
#include <QString>
#include <QStringList>
#include <QVariant>

#include "ndefmessagehandler.h"
#include "nfcagent.h"

namespace ConnUi {

// The agent object that the NFC daemon calls. The slots have the names of the D-Bus methods.
class NfcAgentPrivate : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.nokia.nfc.UIAgent")

public:
    // the names of the values are guesses
    enum RequestType { PairingRequest, ConnectionRequest, DisconnectionRequest, DataDeliveryRequest, SharingRequest, AnyRequest };
    struct Request
    {
        Request(RequestType type, const QVariant &key, const QDBusMessage &message)
            : type(type), key(key), message(message) {}

        RequestType type;        // 0x0
        QVariant key;            // 0x8
        QDBusMessage message;    // 0x18
    };

    NfcAgentPrivate(NfcAgent *agent)
        : QDBusAbstractAdaptor(agent),
          agent(agent)
    {
        static int adapterNbr = 0;
        path = QString("/com/nokia/nfcUIAgent/%1").arg(adapterNbr);
        adapterNbr++;
    }

    virtual ~NfcAgentPrivate() { cancelPendingRequests(); }

    void addPendingRequest(NfcAgentPrivate::RequestType type, const QVariant &key, const QDBusMessage &message);
    void addPendingRequest(NfcAgentPrivate::RequestType type, const QDBusObjectPath &target, const QDBusMessage &message)
    {
        addPendingRequest(type, QVariant(target.path()), message);
    }
    void cancelPendingRequests();
    void replyRequest(NfcAgentPrivate::RequestType type, const QVariant &key, const QVariant &value, const QString &error);

public slots:
    void Release() { agent->release(); }

    void RequestBTPairing(QDBusObjectPath target, QString addr, QString name, uint cod, QString pin, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(PairingRequest, target, dbusMessage);
        agent->btPairingRequested(target, addr, name, cod, pin);
    }

    void RequestBTConnection(QDBusObjectPath target, QString addr, QString name, uint cod, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(ConnectionRequest, target, dbusMessage);
        agent->btConnectionRequested(target, addr, name, cod);
    }

    void RequestBTDisconnection(QDBusObjectPath target, QString addr, QString name, uint cod, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(DisconnectionRequest, target, dbusMessage);
        agent->btDisconnectionRequested(target, addr, name, cod);
    }

    void RequestNDEFDataDelivery(NdefMessageHandlerList handlers, QDBusObjectPath target, QByteArray data, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(DataDeliveryRequest, target, dbusMessage);
        agent->dataDeliveryRequested(handlers, target, data);
    }

    void RequestSharingPermission(QString carrier, QDBusVariant info, QStringList resources, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(SharingRequest, info.variant(), dbusMessage);
        agent->sharingPermissionRequested(carrier, info.variant(), resources);
    }

    void RequestSharingSelection(QString carrier, QDBusVariant info, const QDBusMessage &dbusMessage)
    {
        addPendingRequest(SharingRequest, info.variant(), dbusMessage);
        agent->sharingSelectionRequested(carrier, info.variant());
    }

    void NotifyTouch(QDBusObjectPath target, QString status)
    {
        int touchStatus = NfcAgent::Ok;
        if (status != "ok") {
            qWarning("NfcAgent: failed touch status '%s' detected", status.toUtf8().constData());
            touchStatus = NfcAgent::UnknownError;
        }
        if (status == "unsupported-tag-type")
            touchStatus = NfcAgent::UnsupportedTagTypeError;
        else if (status == "malformed-content")
            touchStatus = NfcAgent::MalformedContentError;
        agent->notifyTouch(target, touchStatus);
    }

public:
    NfcAgent *agent;              // 0x8
    QList<Request *> requests;    // 0xc
    QString path;                 // 0x10
};

}

#endif
