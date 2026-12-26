#ifndef NDEFMESSAGEHANDLER_H
#define NDEFMESSAGEHANDLER_H

#include <QDBusObjectPath>
#include <QList>
#include <QString>

class QByteArray;

namespace ConnUi {

class NdefMessageHandlerPrivate;

class NdefMessageHandler    // sizeof 0x8
{

public:
    NdefMessageHandler(const NdefMessageHandler &);
    NdefMessageHandler(const QString &, const QString &, const QString &, const QDBusObjectPath &);
    NdefMessageHandler();
    virtual ~NdefMessageHandler();

public:
    bool isRunningOnForeground() const;
    void forwardData(const QDBusObjectPath &target, const QByteArray &data);
    bool operator==(const NdefMessageHandler &) const;
    NdefMessageHandler &operator=(const NdefMessageHandler &);
    QDBusObjectPath path() const;
    QString service() const;
    QString busType() const;
    QString applicationId() const;

private:
    NdefMessageHandlerPrivate *d_ptr;    // 0x4
};

typedef QList<NdefMessageHandler> NdefMessageHandlerList;

}

#endif
