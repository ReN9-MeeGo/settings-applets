#ifndef BLUETOOTHAGENT_P_H
#define BLUETOOTHAGENT_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusAbstractAdaptor>
#include <QString>
#include <QVariant>

class QDBusMessage;
class QDBusObjectPath;

namespace ConnUi {

class BluetoothDevice;

class BluetoothAgentPrivate : public QDBusAbstractAdaptor
{
    Q_OBJECT

public:
    enum Request { Request_0 };    // values unknown
    enum RequestType { RequestType_0 };    // values unknown

public:
    virtual ~BluetoothAgentPrivate() {}

public slots:
    void Release();
    void Cancel();
    QString RequestPinCode(QDBusObjectPath objPath, QDBusMessage dbusMessage);
    uint RequestPasskey(QDBusObjectPath objPath, QDBusMessage dbusMessage);
    void DisplayPasskey(QDBusObjectPath objPath, uint passkey, uchar entered);
    void RequestConfirmation(QDBusObjectPath objPath, uint passkey, QDBusMessage dbusMessage);
    void Authorize(QDBusObjectPath objPath, QString uuid, QDBusMessage dbusMessage);
    void ConfirmModeChange(QString mode, QDBusMessage dbusMessage);

public:
    void addPendingRequest(BluetoothAgentPrivate::RequestType, const QDBusObjectPath &, const QDBusMessage &);    // ?
    void cancelPendingRequests();    // ?
    void replyRequest(BluetoothAgentPrivate::RequestType, const BluetoothDevice &, const QVariant &, const QString &);    // ?
    void replyModeConfirmationMessage(const QString &);    // ?

private:
    // members: see notes
};

}

#endif
