#ifndef NDEFMESSAGEHANDLER_H
#define NDEFMESSAGEHANDLER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QList>
#include <QString>

class QByteArray;
class QDBusObjectPath;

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
    void forwardData(const QDBusObjectPath &, const QByteArray &);    // ?
    bool operator==(const NdefMessageHandler &) const;
    NdefMessageHandler &operator=(const NdefMessageHandler &);
    void path() const;    // ?
    void service() const;    // ?
    void busType() const;    // ?
    void applicationId() const;    // ?

private:
    NdefMessageHandlerPrivate *d_ptr;    // 0x4
};

class NdefMessageHandlerPrivate
{

public:
    virtual ~NdefMessageHandlerPrivate();

private:
    // members: see notes
};

typedef QList<NdefMessageHandler> NdefMessageHandlerList;

}

#endif
