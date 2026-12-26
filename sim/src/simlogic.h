#ifndef SIMLOGIC_H
#define SIMLOGIC_H

#include <CellularQt/SIM>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QObject>
#include <QString>
#include <simlock.h>
#include "debug.h"
#include "simchecker.h"

using namespace Cellular;
using namespace Cellular::SIM;
using namespace simlock;

class SimContainer;

#define PIN_SERVICE "com.nokia.cellui.pin"
#define PIN_PATH "/com/nokia/cellui/pin"
#define PIN_INTERFACE "com.nokia.cellui.pin.PinCodeQuery"

// The PIN query service of celluid.
class PinQueryInterface : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    bool isValid()
    {
        TRACE << m_interface->isValid();
        return m_interface->isValid();
    }

    PinQueryInterface(const QString &service, QObject *parent) :
        QObject(parent)
    {
        Q_UNUSED(service);
        TRACE;
        m_interface = new QDBusInterface(PIN_SERVICE, PIN_PATH, PIN_INTERFACE, QDBusConnection::systemBus(), this);
        connect(m_interface, SIGNAL(PinQueryEnabled(int)), this, SIGNAL(PinQueryEnabled(int)));
        connect(m_interface, SIGNAL(SimLockUnlockComplete(bool)), this, SIGNAL(SimLockUnlockComplete(bool)));
    }

    void EnablePinQuery(bool enable)
    {
        TRACE << enable;
        m_interface->call("EnablePinQuery", enable);
    }

    void SimLockUnlock()
    {
        TRACE;
        m_interface->call("SimLockUnlock");
    }

    void ChangePinCode()
    {
        TRACE;
        m_interface->call("ChangePinCode");
    }

    virtual ~PinQueryInterface() {}

signals:
    void PinQueryEnabled(int);
    void SimLockUnlockComplete(bool);

private:
    QDBusInterface *m_interface;    // 0x8
};

class SimLogic : public QObject    // sizeof 0x24
{
    Q_OBJECT

public:
    SimLogic(SimContainer *container, QObject *parent = 0);
    virtual ~SimLogic();

signals:
    void setSpinner(bool set);

private slots:
    void onSimCheckerStatusChanged(SimChecker::Status status);
    void onSimLockStatusComplete(SIMLock::SIMLockStatus status, SIMLock::SIMLockError error);
    void onSimSecurityStatusComplete(SIMSecurity::PINQuery secState, SIMError error);
    void onActivationRequested();
    void onUnlockRequested();
    void onEnablePinRequested(bool toggleState);
    void onChangePinRequested();
    void onPinQueryEnabled(int queryState);
    void onSimLockUnlockComplete(bool success);

private:
    QString errorText(SimChecker::Status status);

    SimContainer *m_container;       // 0x8
    SimChecker *m_simChecker;        // 0xc
    SIMSecurity *m_simSecurity;      // 0x10
    SIMLock *m_simLock;              // 0x14
    PinQueryInterface *m_pinQuery;   // 0x18
    SimChecker::Status m_status;     // 0x1c, -1 until known
    bool m_locked;                   // 0x20
    bool m_unlocking;                // 0x21
};

#endif
