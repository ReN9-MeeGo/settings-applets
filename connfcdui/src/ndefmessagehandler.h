#ifndef NDEFMESSAGEHANDLER_H
#define NDEFMESSAGEHANDLER_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>

class QByteArray;
class QDBusObjectPath;

namespace ConnUi {

class NdefMessageHandler    // sizeof 0x8
{

public:
    explicit NdefMessageHandler(const NdefMessageHandler &);
    NdefMessageHandler(const QString &, const QString &, const QString &, const QDBusObjectPath &);
    NdefMessageHandler();
    virtual ~NdefMessageHandler();

public:
    void isRunningOnForeground() const;    // ?
    void forwardData(const QDBusObjectPath &, const QByteArray &);    // ?
    void operator==(const NdefMessageHandler &) const;    // ?
    void operator=(const NdefMessageHandler &);    // ?
    void path() const;    // ?
    void service() const;    // ?
    void busType() const;    // ?
    void applicationId() const;    // ?

private:
    // members: see notes
};

class NdefMessageHandlerPrivate
{

public:
    virtual ~NdefMessageHandlerPrivate();

private:
    // members: see notes
};

}

#endif
