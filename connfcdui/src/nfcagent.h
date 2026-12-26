#ifndef NFCAGENT_H
#define NFCAGENT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "ndefmessagehandler.h"
#include <QDBusObjectPath>
#include <QByteArray>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>

class QDBusObjectPath;

namespace ConnUi {

class NfcAgentPrivate;

class NfcAgent : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString path READ path)
    Q_ENUMS(TouchStatus)

public:
    enum TouchStatus { Ok = 0, UnsupportedTagTypeError = 1, MalformedContentError = 2, UnknownError = 255 };

public:
    explicit NfcAgent(QObject *);
    virtual ~NfcAgent();

signals:
    void release();
    void btPairingRequested(QDBusObjectPath target, QString addr, QString name, uint cod, QString pin);
    void btConnectionRequested(QDBusObjectPath target, QString addr, QString name, uint cod);
    void btDisconnectionRequested(QDBusObjectPath target, QString addr, QString name, uint cod);
    void dataDeliveryRequested(NdefMessageHandlerList handlers, QDBusObjectPath target, QByteArray data);
    void sharingPermissionRequested(QString carrier, QVariant info, QStringList resources);
    void sharingSelectionRequested(QString carrier, QVariant info);
    void notifyTouch(QDBusObjectPath target, int touchStatus);

public:
    void btPairingRequestGranted(const QDBusObjectPath &);    // ?
    void btConnectionRequestGranted(const QDBusObjectPath &);    // ?
    void btDisconnectionRequestGranted(const QDBusObjectPath &);    // ?
    void dataDeliveryGranted(const QDBusObjectPath &);    // ?
    void rejectDevice(const QDBusObjectPath &);    // ?
    void replyError(const QDBusObjectPath &, const QString &);    // ?
    void acceptSharing(const QVariant &);    // ?
    void rejectSharing(const QVariant &);    // ?
    QString path() const;

private:
    friend class NfcAgentPrivate;
    NfcAgentPrivate *d_ptr;    // 0x8
};

}

#endif
