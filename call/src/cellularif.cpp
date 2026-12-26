#include "cellularif.h"

#include "dcpcall.h"
#include "debug.h"


void CellularIf::cellularClipCheckComplete(bool result, SupplementaryServices::Error error)
{
    TRACE << result << error;
    m_services->disconnect();
    if (tryLater(error))
        return;
    handleError(error);
    emit clipCheckComplete(result, mapSSError(error));
}

CellularIf::CellularIf(QObject *parent) :
    QObject(parent),
    m_services(0)
{
    TRACE;
    m_services = new SupplementaryServices(this);
}

void CellularIf::handleAction(CellularAction action)
{
    TRACE << action.type;
    m_action = action;
    if (m_services->isBusy())
        connect(m_services, SIGNAL(statusChanged(bool)), this, SLOT(handleAction()));
    else
        handleAction();
    TRACE << "out";
}

Cellular::SupplementaryServices::DivertServiceCode CellularIf::mapDivertType(CellularAction::DivertType type)
{
    TRACE << type;
    switch (type) {
    case CellularAction::Unconditional:
        return SupplementaryServices::CallForwardingUnconditional;
    case CellularAction::Busy:
        return SupplementaryServices::CallForwardingBusy;
    case CellularAction::NoReply:
        return SupplementaryServices::CallForwardingNoReply;
    default:
        return SupplementaryServices::CallForwardingNotReachable;
    }
}

CellularIf::~CellularIf()
{
    TRACE;
}

void CellularIf::handleAction()
{
    TRACE;
    m_services->disconnect();
    switch (m_action.type) {
    case CellularAction::Barring:
        break;
    case CellularAction::Divert:
        switch (m_action.operation) {
        case CellularAction::Check:
            connect(m_services, SIGNAL(checkDivertCompleted(SupplementaryServices::DivertServiceList, SupplementaryServices::Error)),
                    this, SLOT(cellularCallForwardingCheckComplete(SupplementaryServices::DivertServiceList, SupplementaryServices::Error)));
            m_services->checkDivert(mapDivertType(), SupplementaryServices::Telephony);
            break;
        case CellularAction::Activate:
            connect(m_services, SIGNAL(registerDivertCompleted(SupplementaryServices::Error)),
                    this, SLOT(cellularCallForwardingChangeComplete(SupplementaryServices::Error)));
            m_services->registerDivert(mapDivertType(), SupplementaryServices::Telephony, m_action.number, m_action.delay);
            break;
        default:
            connect(m_services, SIGNAL(eraseDivertCompleted(SupplementaryServices::Error)),
                    this, SLOT(cellularCallForwardingChangeComplete(SupplementaryServices::Error)));
            m_services->eraseDivert(mapDivertType(), SupplementaryServices::Telephony);
            break;
        }
        break;
    case CellularAction::Waiting:
        switch (m_action.operation) {
        case CellularAction::Check:
            connect(m_services, SIGNAL(checkWaitingCompleted(SupplementaryServices::BasicServiceList, SupplementaryServices::Error)),
                    this, SLOT(cellularCallWaitingCheckComplete(SupplementaryServices::BasicServiceList, SupplementaryServices::Error)));
            m_services->checkWaiting(SupplementaryServices::AllBasicServices);
            break;
        case CellularAction::Activate:
            connect(m_services, SIGNAL(activateWaitingCompleted(SupplementaryServices::Error)),
                    this, SLOT(cellularCallWaitingChangeComplete(SupplementaryServices::Error)));
            m_services->activateWaiting(SupplementaryServices::Telephony);
            break;
        default:
            connect(m_services, SIGNAL(deactivateWaitingCompleted(SupplementaryServices::Error)),
                    this, SLOT(cellularCallWaitingChangeComplete(SupplementaryServices::Error)));
            m_services->deactivateWaiting(SupplementaryServices::Telephony);
            break;
        }
        break;
    case CellularAction::Clip:
        if (m_action.operation == CellularAction::Check) {
            connect(m_services, SIGNAL(checkClipCompleted(bool, SupplementaryServices::Error)),
                    this, SLOT(cellularClipCheckComplete(bool, SupplementaryServices::Error)));
            m_services->checkClip();
        }
        break;
    case CellularAction::Clir:
    default:
        if (m_action.operation == CellularAction::Check) {
            connect(m_services, SIGNAL(checkClirCompleted(SupplementaryServices::ClirStatus, SupplementaryServices::Error)),
                    this, SLOT(cellularClirCheckComplete(SupplementaryServices::ClirStatus, SupplementaryServices::Error)));
            m_services->checkClir();
        }
        break;
    }
    TRACE << "out";
}

CellularIfConstants::ClirStatus CellularIf::mapClirStatus(Cellular::SupplementaryServices::ClirStatus status)
{
    TRACE << status;
    switch (status) {
    case SupplementaryServices::ClirUnknown:
        return CellularIfConstants::ClirUnknown;
    case SupplementaryServices::ClirPermanent:
        return CellularIfConstants::ClirPermanent;
    case SupplementaryServices::ClirOn:
        return CellularIfConstants::ClirOn;
    default:
        return CellularIfConstants::ClirOff;
    }
}

CellularIfConstants::SSError CellularIf::mapSSError(Cellular::SupplementaryServices::Error error)
{
    TRACE << error;
    switch (error) {
    case SupplementaryServices::Success:
        return CellularIfConstants::Success;
    case SupplementaryServices::Failure:
        return CellularIfConstants::Failure;
    case SupplementaryServices::NotProvisioned:
        return CellularIfConstants::NotProvisioned;
    case SupplementaryServices::WrongPassword:
        return CellularIfConstants::WrongPassword;
    case SupplementaryServices::InvalidTelephoneNumber:
        return CellularIfConstants::InvalidTelephoneNumber;
    case SupplementaryServices::OverridenError:
        return CellularIfConstants::OverridenError;
    case SupplementaryServices::Incompatibility:
        return CellularIfConstants::Incompatibility;
    case SupplementaryServices::NotAvailable:
        return CellularIfConstants::NotAvailable;
    case SupplementaryServices::TooManyPasswordAttempts:
        return CellularIfConstants::TooManyPasswordAttempts;
    case SupplementaryServices::SubscriptionViolation:
        return CellularIfConstants::SubscriptionViolation;
    case SupplementaryServices::FixedDialNumbers:
        return CellularIfConstants::FixedDialNumbers;
    case SupplementaryServices::Busy:
        return CellularIfConstants::Busy;
    case SupplementaryServices::Suspended:
        return CellularIfConstants::Suspended;
    default:
        return CellularIfConstants::UnknownError;
    }
}

bool CellularIf::tryLater(Cellular::SupplementaryServices::Error error)
{
    if (error == SupplementaryServices::Busy || error == SupplementaryServices::Suspended) {
        emit requeueCellularAction();
        return true;
    }
    return false;
}

void CellularIf::cellularCallForwardingCheckComplete(SupplementaryServices::DivertServiceList list, SupplementaryServices::Error error)
{
    TRACE;
    m_services->disconnect();
    if (tryLater(error))
        return;
    bool ok = handleError(error);
    bool active = false;
    QString number = "";
    int delay = 0;
    if (ok) {
        SupplementaryServices::DivertService service;
        for (int i = 0; i < list.count(); i++) {
            service = list.at(i);
            if (service.basicService == SupplementaryServices::Telephony) {
                active = service.active;
                number = service.telephoneNumber;
                delay = service.forwardDelay;
                break;
            }
        }
    }
    emit callForwardingCheckComplete(m_action.divertType, active, number, delay, ok);
}

void CellularIf::cellularCallForwardingChangeComplete(SupplementaryServices::Error error)
{
    TRACE;
    m_services->disconnect();
    if (tryLater(error))
        return;
    bool ok = handleError(error);
    if (m_action.operation == CellularAction::Activate)
        emit callForwardingActivateComplete(ok);
    else
        emit callForwardingCancelComplete(ok);
}

void CellularIf::cellularCallWaitingCheckComplete(SupplementaryServices::BasicServiceList list, SupplementaryServices::Error error)
{
    TRACE;
    m_services->disconnect();
    if (tryLater(error))
        return;
    bool ok = handleError(error);
    bool active = false;
    if (ok) {
        for (int i = 0; i < list.count(); i++) {
            if (list.at(i) == SupplementaryServices::Telephony) {
                active = true;
                break;
            }
        }
    }
    emit callWaitingCheckComplete(active, ok);
}

bool CellularIf::handleError(Cellular::SupplementaryServices::Error error)
{
    TRACE << error << m_action.operation << m_action.type;
    bool ignore = false;
    switch (error) {
    case SupplementaryServices::Success:
    case SupplementaryServices::Busy:
    case SupplementaryServices::Suspended:
        ignore = true;
        break;
    case SupplementaryServices::InvalidTelephoneNumber:
        if (m_action.type == CellularAction::Divert && m_action.operation == CellularAction::Activate)
            emit errorOccured(qtTrId(DcpCall::InvalidNumberError));
        break;
    case SupplementaryServices::OverridenError:
    case SupplementaryServices::Incompatibility:
        emit errorOccured(qtTrId(DcpCall::ServiceConflictError));
        break;
    case SupplementaryServices::NotAvailable:
        emit errorOccured(qtTrId(DcpCall::NoServiceError));
        break;
    case SupplementaryServices::NotProvisioned:
        if (m_action.type == CellularAction::Clir && m_action.operation == CellularAction::Check)
            ignore = true;
        break;
    default:
        break;
    }
    if (ignore)
        return true;
    if (m_action.operation != CellularAction::Check) {
        switch (m_action.type) {
        case CellularAction::Barring:
            emit errorOccured(qtTrId(DcpCall::BarringStatusError));
            break;
        case CellularAction::Divert:
            emit errorOccured(qtTrId(DcpCall::ForwardStatusError));
            break;
        case CellularAction::Waiting:
            emit errorOccured(qtTrId(DcpCall::WaitingStatusError));
            break;
        case CellularAction::Clir:
            emit errorOccured(qtTrId(DcpCall::CallerIdStatusError));
            break;
        default:
            break;
        }
    } else {
        TRACE << "Checking value failed";
        emit checkFailed();
    }
    return false;
}

void CellularIf::cellularCallWaitingChangeComplete(SupplementaryServices::Error error)
{
    TRACE;
    m_services->disconnect();
    if (tryLater(error))
        return;
    bool ok = handleError(error);
    if (m_action.operation == CellularAction::Activate)
        emit callWaitingActivateComplete(ok);
    else
        emit callWaitingCancelComplete(ok);
}

Cellular::SupplementaryServices::DivertServiceCode CellularIf::mapDivertType()
{
    TRACE << m_action.divertType;
    return mapDivertType(m_action.divertType);
}

void CellularIf::cellularClirCheckComplete(SupplementaryServices::ClirStatus clirStatus, SupplementaryServices::Error error)
{
    TRACE << clirStatus << error;
    m_services->disconnect();
    if (tryLater(error))
        return;
    handleError(error);
    emit clirCheckComplete(mapClirStatus(clirStatus), mapSSError(error));
}

// not called; a leftover of Nokia's own testing
Cellular::SupplementaryServices::Error CellularIf::simulateError(Cellular::SupplementaryServices::Error error)
{
    if (m_action.type == CellularAction::Divert && m_action.divertType == CellularAction::Unconditional)
        return SupplementaryServices::NotProvisioned;
    return error;
}
