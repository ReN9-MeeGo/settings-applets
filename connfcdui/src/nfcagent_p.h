#ifndef NFCAGENT_P_H
#define NFCAGENT_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QByteArray>
#include <QDBusAbstractAdaptor>
#include <QDBusVariant>
#include <QString>
#include <QStringList>
#include <QVariant>

class QDBusMessage;
class QDBusObjectPath;

namespace ConnUi {

class NfcAgentPrivate : public QDBusAbstractAdaptor
{
    Q_OBJECT

public:
    enum Request { Request_0 };    // values unknown
    enum RequestType { RequestType_0 };    // values unknown

public:
    virtual ~NfcAgentPrivate() {}

public slots:
    void Release();
    void RequestBTPairing(QDBusObjectPath target, QString addr, QString name, uint cod, QString pin, QDBusMessage dbusMessage);
    void RequestBTConnection(QDBusObjectPath target, QString addr, QString name, uint cod, QDBusMessage dbusMessage);
    void RequestBTDisconnection(QDBusObjectPath target, QString addr, QString name, uint cod, QDBusMessage dbusMessage);
    void RequestNDEFDataDelivery(NdefMessageHandlerList handlers, QDBusObjectPath target, QByteArray data, QDBusMessage dbusMessage);
    void RequestSharingPermission(QString carrier, QDBusVariant info, QStringList resources, QDBusMessage dbusMessage);
    void RequestSharingSelection(QString carrier, QDBusVariant info, QDBusMessage dbusMessage);
    void NotifyTouch(QDBusObjectPath target, QString status);

public:
    void addPendingRequest(NfcAgentPrivate::RequestType, const QDBusObjectPath &, const QDBusMessage &);    // ?
    void cancelPendingRequests();    // ?
    void replyRequest(NfcAgentPrivate::RequestType, const QVariant &, const QVariant &, const QString &);    // ?
    void addPendingRequest(NfcAgentPrivate::RequestType, const QVariant &, const QDBusMessage &);    // ?

private:
    // members: see notes
};

}

#endif
