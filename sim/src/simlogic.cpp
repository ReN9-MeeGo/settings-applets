#include "simlogic.h"

#include <MBanner>
#include "dcpsim.h"
#include "simcontainer.h"

// The original makes a QString of the method name and does not use it.
static inline PinQueryInterface *named(PinQueryInterface *pinQuery, const QString &method)
{
    Q_UNUSED(method);
    return pinQuery;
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

void SimLogic::onUnlockRequested()
{
    TRACE;
    if (m_pinQuery->isValid()) {
        named(m_pinQuery, "SimLockUnlock")->SimLockUnlock();
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

SimLogic::~SimLogic()
{
    TRACE;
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
    case SimChecker::SimLocked:
        m_container->showErrorItem("");
        m_container->showUnlockSimItem(true);
        break;
    case SimChecker::CodeRequired:
        m_container->showPinRequestItem(false);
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

void SimLogic::onSimSecurityStatusComplete(SIMSecurity::PINQuery secState, SIMError error)
{
    TRACE << secState << error << "is locked:" << m_locked;
    if (error != NoError) {
        if (!(m_locked && error == Modem))
            m_container->showErrorItem(qtTrId(DcpSim::SimErrorText));
    } else {
        m_container->showErrorItem("");
        switch (secState) {
        case SIMSecurity::Enabled:
            m_container->showPinRequestItem(true);
            m_container->setPinRequestState(true);
            break;
        case SIMSecurity::Disabled:
            m_container->showPinRequestItem(true);
            m_container->setPinRequestState(false);
            break;
        default:
            m_container->showErrorItem(qtTrId(DcpSim::SimErrorText));
            break;
        }
    }
}

void SimLogic::onActivationRequested()
{
    TRACE;
    QDBusInterface pinQuery(PIN_SERVICE, PIN_PATH, PIN_INTERFACE, QDBusConnection::systemBus());
    if (pinQuery.isValid())
        pinQuery.call(QString("LaunchPinQuery"), QString("PIN"));
    else
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
}

void SimLogic::onEnablePinRequested(bool toggleState)
{
    TRACE << toggleState;
    if (m_pinQuery->isValid()) {
        named(m_pinQuery, "EnablePinQuery")->EnablePinQuery(toggleState);
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

void SimLogic::onChangePinRequested()
{
    TRACE;
    if (m_pinQuery->isValid()) {
        named(m_pinQuery, "ChangePinCode")->ChangePinCode();
    } else {
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
    }
}

void SimLogic::onPinQueryEnabled(int queryState)
{
    TRACE << queryState;
    if (queryState == SIMSecurity::UnknownState) {
        TRACE << "state unknown, setting to" << (m_container->pinSwitchState() ? 0 : 1);
        m_container->setPinRequestState(!m_container->pinSwitchState());
    } else {
        m_container->setPinRequestState(queryState == SIMSecurity::Enabled);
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

QString SimLogic::errorText(SimChecker::Status status)
{
    TRACE << status;
    QString text("");
    switch (int(status)) {
    case -1:
    case SimChecker::Rejected:
    case SimChecker::NotReady:
        text = qtTrId(DcpSim::SimErrorText);
        break;
    case SimChecker::NoSim:
        text = qtTrId(DcpSim::SimNotAvailableText);
        break;
    case SimChecker::Offline:
        text = qtTrId(DcpSim::FlightModeText);
        break;
    default:
        break;
    }
    return text;
}
