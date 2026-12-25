#include "simlogic.h"

#include <MBanner>
#include <QDBusConnection>
#include <QDBusInterface>
#include "dcpsim.h"
#include "debug.h"
#include "simcontainer.h"

#define PIN_SERVICE "com.nokia.cellui.pin"
#define PIN_PATH "/com/nokia/cellui/pin"
#define PIN_INTERFACE "com.nokia.cellui.pin.PinCodeQuery"

bool PinQueryInterface::isValid()
{
    TRACE << m_interface->isValid();
    return m_interface->isValid();
}

PinQueryInterface::PinQueryInterface(const QString &service, QObject *parent) :
    QObject(parent)
{
    Q_UNUSED(service);
    TRACE;
    m_interface = new QDBusInterface(PIN_SERVICE, PIN_PATH, PIN_INTERFACE, QDBusConnection::systemBus(), this);
    connect(m_interface, SIGNAL(PinQueryEnabled(int)), this, SIGNAL(PinQueryEnabled(int)));
    connect(m_interface, SIGNAL(SimLockUnlockComplete(bool)), this, SIGNAL(SimLockUnlockComplete(bool)));
}

void PinQueryInterface::EnablePinQuery(bool enable)
{
    TRACE << enable;
    m_interface->call("EnablePinQuery", enable);
}

void PinQueryInterface::SimLockUnlock()
{
    TRACE;
    m_interface->call("SimLockUnlock");
}

void PinQueryInterface::ChangePinCode()
{
    TRACE;
    m_interface->call("ChangePinCode");
}

SimLogic::SimLogic(SimContainer *container, QObject *parent) :
    QObject(parent),
    m_container(container),
    m_simChecker(0),
    m_simSecurity(0),
    m_simLock(0),
    m_pinQuery(0),
    m_status(SimChecker::Status(-1)),
    m_locked(false),
    m_unlocking(false)
{
    TRACE;
    connect(m_container, SIGNAL(activationRequested()), this, SLOT(onActivationRequested()));
    connect(m_container, SIGNAL(unlockRequested()), this, SLOT(onUnlockRequested()));
    connect(m_container, SIGNAL(pinRequestToggled(bool)), this, SLOT(onEnablePinRequested(bool)));
    connect(m_container, SIGNAL(changePinRequested()), this, SLOT(onChangePinRequested()));

    m_simChecker = new SimChecker(this);
    connect(m_simChecker, SIGNAL(statusChange(SimChecker::Status)),
            this, SLOT(onSimCheckerStatusChanged(SimChecker::Status)), Qt::UniqueConnection);

    m_simLock = new SIMLock(this);
    connect(m_simLock, SIGNAL(simLockStatusComplete(SIMLock::SIMLockStatus, SIMLock::SIMLockError)),
            this, SLOT(onSimLockStatusComplete(SIMLock::SIMLockStatus,SIMLock::SIMLockError)), Qt::QueuedConnection);

    m_simSecurity = new SIMSecurity(this);
    connect(m_simSecurity, SIGNAL(pinQueryStateComplete(SIMSecurity::PINQuery, SIMError)),
            this, SLOT(onSimSecurityStatusComplete(SIMSecurity::PINQuery, SIMError)), Qt::QueuedConnection);

    m_pinQuery = new PinQueryInterface("com.nokia.cellui.settings", this);
    connect(m_pinQuery, SIGNAL(PinQueryEnabled(int)), this, SLOT(onPinQueryEnabled(int)), Qt::UniqueConnection);
    connect(m_pinQuery, SIGNAL(SimLockUnlockComplete(bool)), this, SLOT(onSimLockUnlockComplete(bool)));
}

void SimLogic::onPinQueryEnabled(int queryState)
{
    TRACE << queryState;
    if (queryState == -1) {
        TRACE << "state unknown, setting to" << (m_container->pinSwitchState() ? 0 : 1);
        m_container->setPinRequestState(!m_container->pinSwitchState());
    } else {
        m_container->setPinRequestState(queryState == 1);
    }
}

void SimLogic::onSimLockUnlockComplete(bool success)
{
    TRACE << success;
    m_unlocking = success;
    if (success)
        m_simLock->simLockStatus();
    emit setSpinner(m_unlocking);
}

void SimLogic::onSimCheckerStatusChanged(SimChecker::Status status)
{
    TRACE << status;
    m_status = status;
    if (status == SimChecker::CodeRequired) {
        m_container->showActivateSimItem(true);
        return;
    }
    m_container->showActivateSimItem(false);

    switch (int(status)) {
    case SimChecker::CodeRequired:
        m_container->showPinRequestItem(false);
        break;
    case SimChecker::SimLocked:
        m_container->showErrorItem("");
        m_container->showUnlockSimItem(true);
        break;
    case -1:
    case SimChecker::NoSim:
    case SimChecker::NotReady:
        if (m_unlocking) {
            TRACE << "ignore init errors while opening";
            break;
        }
    case SimChecker::Rejected:
    case SimChecker::Offline:
        m_container->showErrorItem(errorText(status));
        break;
    case SimChecker::Ready:
        break;
    }
    if (m_unlocking && status != SimChecker::NotReady) {
        m_unlocking = false;
        emit setSpinner(false);
    }
    m_simLock->simLockStatus();
}

QString SimLogic::errorText(SimChecker::Status status)
{
    TRACE << status;
    QString text("");
    switch (int(status)) {
    case SimChecker::NoSim:
        text = qtTrId(DcpSim::SimNotAvailableText);
        break;
    case SimChecker::CodeRequired:
    case SimChecker::Ready:
    case SimChecker::SimLocked:
        break;
    case SimChecker::Offline:
        text = qtTrId(DcpSim::FlightModeText);
        break;
    case -1:
    case SimChecker::Rejected:
    case SimChecker::NotReady:
        text = qtTrId(DcpSim::SimErrorText);
        break;
    }
    return text;
}

void SimLogic::onSimLockStatusComplete(SIMLock::SIMLockStatus status, SIMLock::SIMLockError error)
{
    TRACE << status << error;
    if (m_status == SimChecker::CodeRequired) {
        TRACE << "Don't show the unlock button because SIM is not activated -> celluid won't allow it";
    } else if (error != SIMLock::NoError) {
        m_container->showErrorItem(qtTrId(DcpSim::SimErrorText));
    } else {
        m_locked = status != 0 && status != 1;
        m_container->showUnlockSimItem(m_locked);
        if (m_status == SimChecker::Ready || m_status == SimChecker::SimLocked)
            m_simSecurity->pinQueryState(SIMSecurity::PIN);
    }
}

void SimLogic::onActivationRequested()
{
    TRACE;
    QDBusInterface pinQuery(PIN_SERVICE, PIN_PATH, PIN_INTERFACE, QDBusConnection::systemBus());
    if (pinQuery.isValid())
        pinQuery.call("LaunchPinQuery", QString("PIN"));
    else
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
}

void SimLogic::onEnablePinRequested(bool toggleState)
{
    TRACE << toggleState;
    if (m_pinQuery->isValid()) {
        QString method("EnablePinQuery");
        m_pinQuery->EnablePinQuery(toggleState);
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

void SimLogic::onUnlockRequested()
{
    TRACE;
    if (m_pinQuery->isValid()) {
        QString method("SimLockUnlock");
        m_pinQuery->SimLockUnlock();
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

void SimLogic::onChangePinRequested()
{
    TRACE;
    if (m_pinQuery->isValid()) {
        QString method("ChangePinCode");
        m_pinQuery->ChangePinCode();
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

void SimLogic::onSimSecurityStatusComplete(SIMSecurity::PINQuery secState, SIMError error)
{
    TRACE << secState << error << "is locked:" << m_locked;
    if (error == NoError) {
        m_container->showErrorItem("");
        if (secState == SIMSecurity::Enabled) {
            m_container->showPinRequestItem(true);
            m_container->setPinRequestState(true);
        } else if (secState == SIMSecurity::Disabled) {
            m_container->showPinRequestItem(true);
            m_container->setPinRequestState(false);
        } else {
            m_container->showErrorItem(qtTrId(DcpSim::SimErrorText));
        }
    } else if (!(m_locked && error == Modem)) {
        m_container->showErrorItem(qtTrId(DcpSim::SimErrorText));
    }
}

SimLogic::~SimLogic()
{
    TRACE;
}
