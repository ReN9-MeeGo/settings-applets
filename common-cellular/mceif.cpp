#include "mceif.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <mce/dbus-names.h>
#include <mce/mode-names.h>
#include "debug.h"

MceIf::MceIf(QObject *parent) :
    QObject(parent),
    m_mce(0),
    m_offline(-1),
    m_calling(-1)
{
    TRACE;
    initIf();
}

void MceIf::initIf()
{
    TRACE;
    if (m_mce) {
        if (m_mce->isValid())
            return;
        delete m_mce;
        m_mce = 0;
    }
    m_mce = new QDBusInterface(MCE_SERVICE, MCE_REQUEST_PATH, MCE_REQUEST_IF, QDBusConnection::systemBus(), this);
    bool connected = QDBusConnection::systemBus().connect(MCE_SERVICE, MCE_SIGNAL_PATH, MCE_SIGNAL_IF,
                                                          MCE_RADIO_STATES_SIG, QString("u"),
                                                          this, SLOT(doOfflineChanged(unsigned int)));
    TRACE << "Offline connected:" << connected;
    connected = QDBusConnection::systemBus().connect(MCE_SERVICE, MCE_SIGNAL_PATH, MCE_SIGNAL_IF,
                                                     MCE_CALL_STATE_SIG, QString("ss"),
                                                     this, SLOT(doCallingChanged(const QString &, const QString &)));
    TRACE << "Calling connected:" << connected;
}

bool MceIf::isOffline()
{
    if (m_offline == -1)
        checkOffline();
    TRACE << m_offline;
    return offlineToBool();
}

void MceIf::setOnline()
{
    TRACE;
    QDBusMessage reply = m_mce->call(MCE_RADIO_STATES_CHANGE_REQ, uint(MCE_RADIO_STATE_MASTER), uint(MCE_RADIO_STATE_MASTER));
    if (reply.type() == QDBusMessage::ReplyMessage) {
        TRACE << "Replied. Wait for status change.";
    } else if (reply.type() == QDBusMessage::ErrorMessage) {
        WARNING << "Can't change offline status! Error:" << reply.errorName() << reply.errorMessage();
    } else {
        TRACE << "reply type:" << reply.type();
    }
}

// NONMATCHING: two stack slots (this and a temporary) are swapped; bisim says equal.
void MceIf::checkOffline()
{
    TRACE;
    initIf();
    bool ok = false;
    bool offline = false;
    QDBusMessage reply = m_mce->call(MCE_RADIO_STATES_GET);
    ok = false;
    if (reply.type() == QDBusMessage::ErrorMessage) {
        WARNING << "Can't get offline status! Error:" << reply.errorName() << reply.errorMessage();
    } else if (reply.type() == QDBusMessage::ReplyMessage && reply.arguments().count() > 0) {
        uint states = reply.arguments().at(0).toUInt(&ok);
        if ((states & MCE_RADIO_STATE_MASTER) == 0)
            offline = true;
    } else {
        TRACE << "reply type:" << reply.type();
    }
    if (offline)
        m_offline = 1;
    else
        m_offline = 0;
}

void MceIf::doOfflineChanged(unsigned int s)
{
    if (s & MCE_RADIO_STATE_MASTER)
        m_offline = 1;
    else
        m_offline = 0;
    TRACE << "Bit mask:" << s << "m_offline:" << m_offline;
    emit offlineChanged(offlineToBool());
}

bool MceIf::isCalling()
{
    if (m_calling == -1)
        checkCalling();
    TRACE << m_calling;
    return callingToBool();
}

void MceIf::doCallingChanged(const QString &call, const QString &emergency)
{
    if (call == MCE_CALL_STATE_NONE)
        m_calling = 0;
    else
        m_calling = 1;
    TRACE << call << emergency << "m_calling:" << m_calling;
    emit callingChanged(callingToBool());
}

void MceIf::checkCalling()
{
    TRACE;
    initIf();
    QDBusMessage reply = m_mce->call(MCE_CALL_STATE_GET);
    QString state = "active";
    if (reply.type() == QDBusMessage::ErrorMessage) {
        WARNING << "Can't get call status! Error:" << reply.errorName() << reply.errorMessage();
    } else if (reply.type() == QDBusMessage::ReplyMessage && reply.arguments().count() > 0) {
        state = reply.arguments().at(0).toString();
    } else {
        TRACE << "reply type:" << reply.type();
    }
    if (state == MCE_CALL_STATE_NONE)
        m_calling = 0;
    else
        m_calling = 1;
}

bool MceIf::offlineToBool()
{
    return m_offline != 0;
}

bool MceIf::callingToBool()
{
    return m_calling != 0;
}
