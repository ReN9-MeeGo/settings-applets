#ifndef BLUETOOTHOBEXAGENT_P_H
#define BLUETOOTHOBEXAGENT_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusAbstractAdaptor>
#include <QString>
#include "bluetoothobexagent.h"

class QDBusMessage;
class QDBusObjectPath;

namespace ConnUi {

class BluetoothObexAgentPrivate : public QDBusAbstractAdaptor    // sizeof 0x38
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.openobex.Agent")

public:
    BluetoothObexAgentPrivate(BluetoothObexAgent::Type, BluetoothObexAgent *);
    virtual ~BluetoothObexAgentPrivate();

public slots:
    void Release();
    QString Request(const QDBusObjectPath &transfer, const QDBusMessage &dbusMessage);
    void Progress(const QDBusObjectPath &transfer, qulonglong transferred);
    void Complete(const QDBusObjectPath &transfer);
    void Error(const QDBusObjectPath &transfer, const QString &message);
    QString Authorize(const QDBusObjectPath &transfer, const QString &btAddress, const QString &name, const QString &type, int length, int time, const QDBusMessage &dbusMessage);
    void Cancel();
    void obexServiceRegistered(const QString &service);
    void obexServiceUnregistered(const QString &service);

private slots:
    void transferStarted(const QDBusObjectPath &transfer);
    void transferProgress(int total, int transfered);
    void transferCompleted(const QDBusObjectPath &transfer, bool success);

public:
    void removeTransfer(const QDBusObjectPath &);    // ?
    void transferProperty(const QDBusObjectPath &, const QString &);    // ?
    void uniqueFileName(const QString &, const QString &);    // ?

private:
    // members: see notes
};

}

#endif
