#include "simchecker.h"

#include <QMetaType>
#include "debug.h"
#include "mceif.h"

void SimChecker::statusChanged(SIMStatus::Status s)
{
    TRACE << s << "old:" << m_status;
    m_status = s;
    emit statusChange(simStatus());
}

void SimChecker::statusComplete(SIMStatus::Status s)
{
    TRACE << s << "old:" << m_status;
    statusChanged(s);
}

bool SimChecker::isCalling()
{
    return m_mceIf->isCalling();
}

SimChecker::SimChecker(QObject *parent) :
    QObject(parent),
    m_mceIf(0),
    m_status(SIMStatus::UnknownStatus)
{
    TRACE;
    qRegisterMetaType<SimChecker::Status>("SimChecker::Status");
    SIMStatus *simStatus = new SIMStatus(this);
    m_mceIf = new MceIf(this);
    connect(m_mceIf, SIGNAL(offlineChanged(bool)), this, SLOT(offlineChanged(bool)));
    connect(m_mceIf, SIGNAL(callingChanged(bool)), this, SIGNAL(callingChanged(bool)));
    connect(simStatus, SIGNAL(statusComplete(SIMStatus::Status, SIMError)),
            this, SLOT(statusComplete(SIMStatus::Status)), Qt::QueuedConnection);
    simStatus->status();
    connect(simStatus, SIGNAL(statusChanged(SIMStatus::Status)),
            this, SLOT(statusChanged(SIMStatus::Status)), Qt::QueuedConnection);
}

SimChecker::Status SimChecker::simStatus()
{
    TRACE << m_status;
    SimChecker::Status status;
    if (m_mceIf->isOffline()) {
        status = Offline;
    } else {
        switch (m_status) {
        case SIMStatus::Ok:
            status = Ready;
            break;
        case SIMStatus::NoSIM:
            status = NoSim;
            break;
        case SIMStatus::PINRequired:
        case SIMStatus::PUKRequired:
            status = CodeRequired;
            break;
        case SIMStatus::SIMLockRejected:
            status = SimLocked;
            break;
        case SIMStatus::UnknownStatus:
        case SIMStatus::NotReady:
            status = NotReady;
            break;
        case SIMStatus::PermanentlyBlocked:
        case SIMStatus::Rejected:
        default:
            status = Rejected;
            break;
        }
    }
    TRACE << status;
    return status;
}

void SimChecker::offlineChanged(bool offline)
{
    TRACE << offline;
    emit statusChange(simStatus());
}
