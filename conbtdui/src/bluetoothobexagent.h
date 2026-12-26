#ifndef BLUETOOTHOBEXAGENT_H
#define BLUETOOTHOBEXAGENT_H

#include <QDBusContext>
#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothObexAgentPrivate;

class BluetoothObexAgent : public QObject, protected QDBusContext    // sizeof 0x10
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path)
    Q_PROPERTY(QString remoteDeviceAddress READ remoteDeviceAddress)
    Q_PROPERTY(QString fileName READ fileName)
    Q_PROPERTY(QString mimeType READ mimeType)

public:
    enum Type { Server = 0, Client = 1 };

public:
    BluetoothObexAgent(BluetoothObexAgent::Type type, QObject *parent = 0);
    virtual ~BluetoothObexAgent();

signals:
    void authorizationRequested(const QString &transfer, const QString &name, const QString &mimeType, qulonglong length, int time);
    void progress(const QString &transfer, qulonglong transferred, qulonglong total);
    void complete(const QString &transfer);
    void error(const QString &transfer, const QString &error);
    void cancel();
    void serviceRegistered();
    void serviceUnregistered();

public slots:
    void authorizeTransfer(const QString &transfer, const QString &fileName);
    void rejectTransfer(const QString &transfer);
    void cancelTransfer(const QString &transfer);

public:
    void registerToObexService();
    QString mimeType() const;
    QString fileName() const;
    QString remoteDeviceAddress() const;
    QString path() const;

private:
    Q_DECLARE_PRIVATE(BluetoothObexAgent)
    BluetoothObexAgentPrivate *d_ptr;    // 0xc
};

}

#endif
