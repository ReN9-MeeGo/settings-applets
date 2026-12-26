#include "nfcadapter.h"
#include "nfcadapter_p.h"
#include "nfcagent.h"
#include <connectivitysettings.h>
#include <QtDBus>
#include <radiostate.h>

namespace ConnUi {

NfcAdapterPrivate *NfcAdapterPrivate::instance = 0;
QList<NfcAdapter *> NfcAdapterPrivate::adapters;
bool NfcAdapterPrivate::adapterBroken = false;

bool NfcAdapter::isPowered() const
{
    if (!isValid()) {
        return false;
    }
    d_ptr->getProperties();
    return d_ptr->properties["State"].toString() == "on";
}

void NfcAdapterPrivate::propertyChanged(const QString &property, const QDBusVariant &value)
{
    properties[property] = value.variant();
    QString name = property.toLower();
    if (name == "state") {
        name = "powered";
    }
    if (NfcAdapter::staticMetaObject.indexOfProperty(name.toUtf8()) >= 0) {
        foreach (NfcAdapter *adapter, adapters) {
            emit adapter->propertyChanged(name);
        }
    }
}

void NfcAdapterPrivate::getProperties()
{
    if (propertiesValid || !isValid()) {
        return;
    }
    QDBusReply<QVariantMap> reply = interface->call("GetProperties");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "GetProperties", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        properties = reply.value();
        propertiesValid = true;
    }
}

void NfcAdapter::unregisterAgent(NfcAgent *agent)
{
    if (!isValid() || !agent) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("UnregisterUIAgent",
                                                    qVariantFromValue(QDBusObjectPath(agent->path())));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "UnregisterUIAgent", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void NfcAdapter::registerAgent(NfcAgent *agent)
{
    if (!isValid() || !agent) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call("RegisterUIAgent",
                                                    qVariantFromValue(QDBusObjectPath(agent->path())));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "RegisterUIAgent", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    }
}

void NfcAdapter::setPowered(bool powered)
{
    if (powered && !d_ptr->isNfcServiceStarted()) {
        d_ptr->startNfcService();
        return;
    }
    d_ptr->radioState->setEnabled(powered);
    QString state = "on";
    if (!powered) {
        state = "off";
    }
    d_ptr->setProperty("State", state);
}

void NfcAdapterPrivate::setProperty(const QString &name, const QVariant &value)
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = interface->call("SetProperty", name, qVariantFromValue(QDBusVariant(value)));
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "SetProperty", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
    } else {
        propertiesValid = false;
    }
}

NfcAdapter *NfcAdapter::defaultAdapter()
{
    return new NfcAdapter(0);
}

NfcAdapter::NfcAdapter(QObject *parent)
    : QObject(parent),
      d_ptr(NfcAdapterPrivate::instance)
{
    if (!d_ptr) {
        d_ptr = NfcAdapterPrivate::instance = new NfcAdapterPrivate;
    }
    NfcAdapterPrivate::adapters.append(this);
}

NfcAdapterPrivate::NfcAdapterPrivate()
    : propertiesValid(false),
      interface(0),
      serviceWatcher(0),
      radioState(new RadioState(RadioState::NFC, this))
{
    new NfcHandoverRequestor(this);
    if (!QDBusConnection::systemBus().registerObject("/com/nokia/nfcHandoverRequestor", this)) {
        qWarning("NfcAdapter: Unable to register handler for handover");
    }
    serviceWatcher = new QDBusServiceWatcher("com.nokia.nfc", QDBusConnection::systemBus());
    connect(serviceWatcher, SIGNAL(serviceRegistered(QString)), this, SLOT(serviceRegistered()));
    connect(serviceWatcher, SIGNAL(serviceUnregistered(QString)), this, SLOT(serviceUnregistered()));
    if (!adapterBroken) {
        if (isNfcServiceStarted()) {
            serviceRegistered();
        } else if (radioState->enabled()) {
            startNfcService();
        }
    }
}

void NfcAdapterPrivate::startNfcService()
{
    if (adapterBroken) {
        qWarning("NfcAdapterPrivate: nfcd starting requested, but adapter marked as broken");
        return;
    }
    if (isNfcServiceStarted()) {
        return;
    }
    QDBusConnectionInterface *bus = QDBusConnection::systemBus().interface();
    QDBusReply<void> reply = bus->startService("com.nokia.nfc");
    if (!reply.isValid()) {
        qWarning("NfcAdapter: unable to start service com.nokia.nfc");
    }
}

void NfcAdapterPrivate::serviceRegistered()
{
    if (interface) {
        delete interface;
        interface = 0;
    }
    startTime.start();
    QDBusInterface manager("com.nokia.nfc", "/", "com.nokia.nfc.Manager", QDBusConnection::systemBus());
    if (!manager.isValid()) {
        qWarning("Nfc server does not exist");
        return;
    }
    QDBusReply<QDBusObjectPath> reply = manager.call("DefaultAdapter");
    if (!reply.isValid()) {
        qWarning("%s returned error '%s': %s", "DefaultAdapter", reply.error().name().toUtf8().data(),
                 reply.error().message().toUtf8().data());
        return;
    }
    interface = new QDBusInterface("com.nokia.nfc", reply.value().path(), "com.nokia.nfc.Adapter",
                                   QDBusConnection::systemBus());
    if (!interface->isValid()) {
        qWarning("Unable to get adapter proxy for %s", reply.value().path().toUtf8().constData());
        return;
    }
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "PropertyChanged", this, SLOT(propertyChanged(QString, QDBusVariant)));
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "HandoverStarted", this, SLOT(handoverStarted()));
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "HandoverCarrierSelected", this, SLOT(handoverCarrierSelected(QString)));
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "HandoverCompleted", this, SLOT(handoverCompleted(QString,QDBusVariant)));
    interface->connection().connect(interface->service(), interface->path(), interface->interface(),
                                    "HandoverFailed", this, SLOT(handoverFailed(QString)));
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->adapterValid();
    }
    adapterBroken = false;
}

void NfcAdapterPrivate::handoverCallFinished(QDBusPendingCallWatcher *watcher)
{
    QDBusPendingReply<> reply = *watcher;
    if (reply.isError()) {
        handoverFailed("Unable to start handover: " + reply.error().message());
    }
    watcher->deleteLater();
}

void NfcAdapter::cancelHandoverRequest(const QString &carrier)
{
    if (!isValid()) {
        return;
    }
    QDBusReply<void> reply = d_ptr->interface->call(QDBus::NoBlock, "CancelHandoverRequest", carrier);
}

void NfcAdapter::requestHandover(const QString &carrier, const QString &type)
{
    if (!isValid()) {
        return;
    }
    QDBusPendingCall call = d_ptr->interface->asyncCall("RequestHandover",
            qVariantFromValue(QDBusObjectPath("/com/nokia/nfcHandoverRequestor")), carrier, type);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(call, this);
    connect(watcher, SIGNAL(finished(QDBusPendingCallWatcher*)),
            d_ptr, SLOT(handoverCallFinished(QDBusPendingCallWatcher*)));
}

bool NfcAdapterPrivate::isNfcServiceStarted()
{
    QDBusConnectionInterface *bus = QDBusConnection::systemBus().interface();
    return bus->isServiceRegistered("com.nokia.nfc");
}

void NfcAdapter::setConfirmationEnabled(bool enabled)
{
    ConnectivitySettings settings(ConnectivitySettings::General);
    settings.set("nfc_show_confirmations", enabled);
}

bool NfcAdapter::isConfirmationEnabled() const
{
    ConnectivitySettings settings(ConnectivitySettings::General);
    QVariant value = settings.get("nfc_show_confirmations");
    if (value.isValid() && value.type() == QVariant::Bool) {
        return value.toBool();
    }
    return false;
}

void NfcAdapterPrivate::serviceUnregistered()
{
    if (radioState->enabled() && startTime.elapsed() < 3000) {
        qWarning("NfcAdapterPrivate: nfcd stopped %d msec after launch when adapter is powered", startTime.elapsed());
        qWarning("NfcAdapterPrivate: marking adapter as broken");
        radioState->setEnabled(false);
        adapterBroken = true;
    }
    delete interface;
    interface = 0;
    properties.clear();
    propertiesValid = false;
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->adapterInvalid();
    }
}

NfcAdapterPrivate::~NfcAdapterPrivate()
{
    delete serviceWatcher;
}

void NfcAdapterPrivate::handoverStarted()
{
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->handoverStarted();
    }
}

void NfcAdapterPrivate::handoverFailed(const QString &reason)
{
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->handoverFailed(reason);
    }
}

void NfcAdapterPrivate::handoverCompleted(const QString &carrier, const QDBusVariant &data)
{
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->handoverCompleted(carrier, data.variant());
    }
}

void NfcAdapterPrivate::handoverCarrierSelected(const QString &carrier)
{
    foreach (NfcAdapter *adapter, adapters) {
        emit adapter->handoverCarrierSelected(carrier);
    }
}

NfcAdapter::~NfcAdapter()
{
    NfcAdapterPrivate::adapters.removeAll(this);
    d_ptr = 0;
    if (NfcAdapterPrivate::adapters.isEmpty()) {
        delete NfcAdapterPrivate::instance;
        NfcAdapterPrivate::instance = 0;
    }
}

bool NfcAdapter::isValid() const
{
    return d_ptr->isValid();
}

bool NfcAdapterPrivate::isValid() const
{
    if (!interface) {
        return false;
    }
    return interface->isValid();
}

}
