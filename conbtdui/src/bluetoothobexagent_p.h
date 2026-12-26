#ifndef BLUETOOTHOBEXAGENT_P_H
#define BLUETOOTHOBEXAGENT_P_H

#include <QDBusAbstractAdaptor>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QHash>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVariant>
#include "bluetoothobexagent.h"

class QDBusInterface;

namespace ConnUi {

class BluetoothObexAgentPrivate : public QDBusAbstractAdaptor    // sizeof 0x38
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.openobex.Agent")

public:
    BluetoothObexAgentPrivate(BluetoothObexAgent::Type type, BluetoothObexAgent *parent);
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
    void removeTransfer(const QDBusObjectPath &transfer);
    QVariant transferProperty(const QDBusObjectPath &transfer, const QString &name);
    QString uniqueFileName(const QString &name, const QString &mimeType);

private:
    Q_DECLARE_PUBLIC(BluetoothObexAgent)
    BluetoothObexAgent::Type type;                                    // 0x8
    BluetoothObexAgent *q_ptr;                                        // 0xc
    QString path;                                                     // 0x10
    QString remoteDeviceAddress;                                      // 0x14
    QString fileName;                                                 // 0x18
    QString mimeType;                                                 // 0x1c, never set
    QMap<QDBusObjectPath, QDBusMessage> requests;                     // 0x20
    QHash<QDBusObjectPath, QMap<QString, QVariant> > properties;      // 0x24
    QStringList transfers;                                            // 0x28
    QDBusInterface *obexManager;                                      // 0x2c
    QDBusObjectPath currentTransfer;                                  // 0x30
    bool canceled;                                                    // 0x34
};

}

#endif
