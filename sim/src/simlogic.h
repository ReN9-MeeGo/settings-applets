#ifndef SIMLOGIC_H
#define SIMLOGIC_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <CellularQt/SIM>
#include <QObject>
#include <QString>
#include <simlock.h>
#include "simchecker.h"

using namespace Cellular;
using namespace Cellular::SIM;
using namespace simlock;

class PinQueryInterface : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    PinQueryInterface(const QString &, QObject *);
    virtual ~PinQueryInterface() {}

signals:
    void PinQueryEnabled(int);
    void SimLockUnlockComplete(bool);

public:
    void isValid();    // ?
    void EnablePinQuery(bool);    // ?
    void SimLockUnlock();    // ?
    void ChangePinCode();    // ?

private:
    // members: see notes
};

class SimLogic : public QObject    // sizeof 0x24
{
    Q_OBJECT

public:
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
    // members: see notes
};

#endif
