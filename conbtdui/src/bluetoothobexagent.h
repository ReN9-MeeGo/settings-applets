#ifndef BLUETOOTHOBEXAGENT_H
#define BLUETOOTHOBEXAGENT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QDBusContext>
#include <QObject>
#include <QString>

namespace ConnUi {

class BluetoothObexAgent : public QObject, public QDBusContext    // sizeof 0x10
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path)
    Q_PROPERTY(QString remoteDeviceAddress READ remoteDeviceAddress)
    Q_PROPERTY(QString fileName READ fileName)
    Q_PROPERTY(QString mimeType READ mimeType)

public:
    enum Type { Type_0 };    // values unknown

public:
    BluetoothObexAgent(BluetoothObexAgent::Type, QObject *);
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
    void registerToObexService();    // ?
    QString mimeType() const;
    QString fileName() const;
    QString remoteDeviceAddress() const;
    QString path() const;

private:
    // members: see notes
};

}

#endif
