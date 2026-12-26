#ifndef NDEFMESSAGEHANDLER_H
#define NDEFMESSAGEHANDLER_H

#include "applicationtracker.h"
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

class NdefMessageHandlerPrivate    // sizeof 0x14
{

public:
    NdefMessageHandlerPrivate()
    {
        if (refCount == 0)
            applicationTracker = new ApplicationTracker(0);
        refCount++;
    }
    virtual ~NdefMessageHandlerPrivate();

    static int refCount;
    static ApplicationTracker *applicationTracker;    // shared by all handlers

    QString busType;          // 0x4
    QString service;          // 0x8
    QDBusObjectPath path;     // 0xc
    QString applicationId;    // 0x10
};

typedef QList<NdefMessageHandler> NdefMessageHandlerList;

}

#endif
