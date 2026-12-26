#include "radiostate.h"
#include "radiostate_p.h"
#include <QtDBus>
#include <mce/dbus-names.h>
#include <mce/mode-names.h>

namespace ConnUi {

static RadioStatePrivate *instance = 0;

RadioState::RadioState(Radios radio, QObject *parent)
    : QObject(parent),
      d_ptr(instance)
{
    if (!d_ptr) {
        instance = new RadioStatePrivate;
        d_ptr = instance;
    }
    d_ptr->clients.insert(this, RadioStatePrivate::toMce(radio));
    d_ptr->requestStatus();
}

RadioStatePrivate::RadioStatePrivate()
    : states(0),
      statusWatcher(0),
      interface(0)
{
    if (!QDBusConnection::systemBus().connect(MCE_SERVICE, MCE_SIGNAL_PATH, MCE_SIGNAL_IF, MCE_RADIO_STATES_SIG, "u",
                                              this, SLOT(stateSignal(quint32)))) {
        qWarning("Unable to connect mce radio states signal handler!");
    }
}

void RadioStatePrivate::statusCallback(QDBusPendingCallWatcher *watcher)
{
    QDBusPendingReply<quint32> reply = *watcher;
    if (reply.isError()) {
        QDBusError error = reply.error();
        qWarning("RadioState statusCallback failed: %s, %s", error.name().toUtf8().constData(),
                 error.message().toUtf8().constData());
    } else {
        stateSignal(reply.value());
    }
    statusWatcher->deleteLater();
    statusWatcher = 0;
}

RadioState::Radios RadioStatePrivate::fromMce(quint32 bits)
{
    RadioState::Radios radios = 0;
    if (bits & MCE_RADIO_STATE_MASTER) {
        radios |= RadioState::Master;
    }
    if (bits & MCE_RADIO_STATE_CELLULAR) {
        radios |= RadioState::Cellular;
    }
    if (bits & MCE_RADIO_STATE_WLAN) {
        radios |= RadioState::WLAN;
    }
    if (bits & MCE_RADIO_STATE_BLUETOOTH) {
        radios |= RadioState::Bluetooth;
    }
    if (bits & MCE_RADIO_STATE_NFC) {
        radios |= RadioState::NFC;
    }
    return radios;
}

quint32 RadioStatePrivate::toMce(RadioState::Radios radios)
{
    quint32 bits = 0;
    if (radios & RadioState::Master) {
        bits |= MCE_RADIO_STATE_MASTER;
    }
    if (radios & RadioState::Cellular) {
        bits |= MCE_RADIO_STATE_CELLULAR;
    }
    if (radios & RadioState::WLAN) {
        bits |= MCE_RADIO_STATE_WLAN;
    }
    if (radios & RadioState::Bluetooth) {
        bits |= MCE_RADIO_STATE_BLUETOOTH;
    }
    if (radios & RadioState::NFC) {
        bits |= MCE_RADIO_STATE_NFC;
    }
    return bits;
}

void RadioStatePrivate::requestStatus()
{
    if (!statusWatcher) {
        QDBusPendingCall call = mce()->asyncCall(MCE_RADIO_STATES_GET);
        statusWatcher = new QDBusPendingCallWatcher(call);
        connect(statusWatcher, SIGNAL(finished(QDBusPendingCallWatcher *)),
                this, SLOT(statusCallback(QDBusPendingCallWatcher *)));
    }
}

bool RadioStatePrivate::enabled(RadioState *client) const
{
    quint32 bits = clients.value(client);
    return (states & bits) == bits;
}

RadioState::~RadioState()
{
    d_ptr->clients.remove(this);
    if (d_ptr->clients.count() <= 0) {
        if (instance) {
            delete instance;
            instance = 0;
        }
    }
    d_ptr = 0;
}

void RadioStatePrivate::stateSignal(quint32 radioBits)
{
    states = radioBits;
    foreach (RadioState *client, clients.keys()) {
        emit client->enabledChanged(enabled(client));
    }
}

void RadioStatePrivate::setEnabledCallback(QDBusPendingCallWatcher *watcher)
{
    QDBusPendingReply<> reply = *watcher;
    if (reply.isError()) {
        QDBusError error = reply.error();
        qWarning("RadioState setEnabledCallback failed: %s, %s", error.name().toUtf8().constData(),
                 error.message().toUtf8().constData());
    }
    watcher->deleteLater();
}

RadioStatePrivate::~RadioStatePrivate()
{
    delete statusWatcher;
    delete interface;
    QDBusConnection::systemBus().disconnect(MCE_SERVICE, MCE_SIGNAL_PATH, MCE_SIGNAL_IF, MCE_RADIO_STATES_SIG, "u",
                                            this, SLOT(stateSignal(quint32)));
}

void RadioState::setEnabled(bool enabled)
{
    quint32 bits = d_ptr->clients[this];
    QDBusInterface *mce = d_ptr->mce();
    quint32 states = enabled ? bits : 0;
    QDBusPendingCall call = mce->asyncCall(MCE_RADIO_STATES_CHANGE_REQ, states, bits);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, d_ptr);
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher *)),
            d_ptr, SLOT(setEnabledCallback(QDBusPendingCallWatcher *)));
}

QDBusInterface *RadioStatePrivate::mce()
{
    if (!interface) {
        interface = new QDBusInterface(MCE_SERVICE, MCE_REQUEST_PATH, MCE_REQUEST_IF, QDBusConnection::systemBus());
    }
    return interface;
}

bool RadioState::enabled() const
{
    if (d_ptr->statusWatcher) {
        d_ptr->statusWatcher->waitForFinished();
    }
    return d_ptr->enabled(const_cast<RadioState *>(this));
}

}
