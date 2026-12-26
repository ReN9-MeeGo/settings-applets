#include "actionqueue.h"

#include <MApplication>
#include <MApplicationPage>
#include <MWidget>
#include <MWindow>
#include "cellularif.h"
#include "dcpcall.h"
#include "debug.h"
#include "events.h"
#include <MBanner>
#include "haptics.h"
#include "networkchecker.h"


ActionQueue::ActionQueue(MWidget *parent) :
    QObject(parent),
    m_cellular(0),
    m_network(0),
    m_initializing(false),
    m_checkFailed(false)
{
    TRACE;
    connect(this->parent(), SIGNAL(displayEntered()), this, SLOT(processQueue()));
    connect(this->parent(), SIGNAL(parentChanged()), this, SLOT(connectToPageAppearedSignal()));
}

void ActionQueue::serviceCheckFailed()
{
    if (m_initializing)
        m_checkFailed = true;
    else
        showErrorNotification(qtTrId(DcpCall::SettingsFailedError));
    emit checkFailed();
}

void ActionQueue::showErrorNotification(const QString &error)
{
    TRACE << error << "errorQueue.count()" << m_errors.count();
    emit errorOccured(error);
    if (!m_errors.contains(error)) {
        m_errors.enqueue(error);
        if (m_currentError == "")
            processErrorNotes();
    }
}

void ActionQueue::checkCallSettings()
{
    TRACE;
    initCellularIf();
    m_queue.enqueue(CellularAction(CellularAction::Waiting, CellularAction::Check));
    m_queue.enqueue(CellularAction(CellularAction::Clir, CellularAction::Check));
    m_queue.enqueue(CellularAction(CellularAction::Clip, CellularAction::Check));
    processQueue();
}

void ActionQueue::initCellularIf()
{
    TRACE;
    if (!m_cellular) {
        doInitStarted();
        m_cellular = new CellularIf(this);
        connect(m_cellular, SIGNAL(callForwardingCheckComplete(CellularAction::DivertType, bool, QString, int, bool)),
                this, SLOT(doForwardingCheckCompleted(CellularAction::DivertType, bool, QString, int, bool)));
        connect(m_cellular, SIGNAL(callForwardingActivateComplete(bool)), this, SLOT(doForwardingActivateCompleted(bool)));
        connect(m_cellular, SIGNAL(callForwardingCancelComplete(bool)), this, SLOT(doForwardingCancelCompleted(bool)));
        connect(m_cellular, SIGNAL(callBarringCheckComplete(bool, bool)), this, SLOT(doBarringCheckCompleted(bool, bool)));
        connect(m_cellular, SIGNAL(callBarringActivateComplete(bool)), this, SLOT(doBarringActivateCompleted(bool)));
        connect(m_cellular, SIGNAL(callBarringCancelComplete(bool)), this, SLOT(doBarringCancelCompleted(bool)));
        connect(m_cellular, SIGNAL(callWaitingCheckComplete(bool, bool)), this, SLOT(doWaitingCheckCompleted(bool, bool)));
        connect(m_cellular, SIGNAL(callWaitingActivateComplete(bool)), this, SLOT(doWaitingActivateCompleted(bool)));
        connect(m_cellular, SIGNAL(callWaitingCancelComplete(bool)), this, SLOT(doWaitingCancelCompleted(bool)));
        connect(m_cellular, SIGNAL(clirCheckComplete(CellularIfConstants::ClirStatus, CellularIfConstants::SSError)),
                this, SLOT(doClirCheckCompleted(CellularIfConstants::ClirStatus, CellularIfConstants::SSError)));
        connect(m_cellular, SIGNAL(clipCheckComplete(bool, CellularIfConstants::SSError)),
                this, SLOT(doClipCheckCompleted(bool, CellularIfConstants::SSError)));
        connect(m_cellular, SIGNAL(errorOccured(QString)), this, SLOT(showErrorNotification(QString)), Qt::QueuedConnection);
        connect(m_cellular, SIGNAL(checkFailed()), this, SLOT(serviceCheckFailed()), Qt::QueuedConnection);
        connect(m_cellular, SIGNAL(requeueCellularAction()), this, SLOT(requeueCellularAction()));
    }
    if (!m_network) {
        m_network = new NetworkChecker(this);
        connect(m_network, SIGNAL(networkStatus(bool)), this, SLOT(doNetworkChanged(bool)));
    }
}

void ActionQueue::checkConditionalDiverts()
{
    TRACE;
    initCellularIf();
    m_queue.enqueue(CellularAction(CellularAction::Divert, CellularAction::Check, CellularAction::Busy));
    m_queue.enqueue(CellularAction(CellularAction::Divert, CellularAction::Check, CellularAction::NoReply));
    m_queue.enqueue(CellularAction(CellularAction::Divert, CellularAction::Check, CellularAction::NotReachable));
    processQueue();
}

void ActionQueue::checkDivert(CellularAction::DivertType divertType)
{
    TRACE;
    initCellularIf();
    m_queue.enqueue(CellularAction(CellularAction::Divert, CellularAction::Check, divertType));
    processQueue();
}

void ActionQueue::setDivert(CellularAction::DivertType divertType, bool activate, const QString &number, int delay)
{
    TRACE;
    m_queue.prepend(CellularAction(CellularAction::Divert, activate ? CellularAction::Activate : CellularAction::Cancel,
                                   divertType, number, delay));
    processQueue();
}

void ActionQueue::clearQueue()
{
    TRACE;
    m_queue.clear();
    m_checkFailed = false;
    m_errors.clear();
}

void ActionQueue::setWaiting(bool activate)
{
    TRACE;
    m_queue.prepend(CellularAction(CellularAction::Waiting, activate ? CellularAction::Activate : CellularAction::Cancel));
    processQueue();
}

void ActionQueue::requeueCellularAction()
{
    TRACE << "count:" << m_queue.count() << m_current.type;
    if (m_current.type != CellularAction::None) {
        m_queue.enqueue(m_current);
        m_current.clear();
    }
    processQueue();
}

void ActionQueue::doForwardingCheckCompleted(CellularAction::DivertType divertType, bool active, const QString &number, int delay, bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit forwardingCheckComplete(divertType, active, number, delay, success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doForwardingActivateCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit forwardingActivateComplete(success, m_current);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doForwardingCancelCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit forwardingCancelComplete(success, m_current);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doWaitingCheckCompleted(bool active, bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit waitingCheckComplete(active, success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doWaitingActivateCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit waitingActivateComplete(success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doWaitingCancelCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit waitingCancelComplete(success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doClirCheckCompleted(CellularIfConstants::ClirStatus s, CellularIfConstants::SSError e)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit clirCheckComplete(s, e);
        m_current.clear();
        processQueue();
    }
}

// NONMATCHING: two stack slots of the traces are swapped; bisim says equal
void ActionQueue::processQueue()
{
    TRACE << ">>>>>>>> count:" << m_queue.count() << m_current.type << canUpdate();
    if (m_queue.isEmpty()) {
        TRACE << "No actions to process";
        emit queueProcessed();
    } else if (!m_cellular || m_current.type != CellularAction::None || !canUpdate()) {
        TRACE << "Can't take new action...";
    } else {
        while (m_current.type == CellularAction::None && !m_queue.isEmpty()) {
            m_current = m_queue.dequeue();
            TRACE << "handle action:" << m_current.type;
            if (m_current.type != CellularAction::None) {
                m_cellular->handleAction(m_current);
                return;
            }
        }
    }
}

void ActionQueue::doInitStarted()
{
    TRACE;
    m_initializing = true;
    connect(this, SIGNAL(queueProcessed()), this, SLOT(doInitFinished()), Qt::UniqueConnection);
}

void ActionQueue::doClipCheckCompleted(bool result, CellularIfConstants::SSError e)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit clipCheckComplete(result, e);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doBarringCheckCompleted(bool active, bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit barringCheckComplete(active, success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doBarringActivateCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit barringActivateComplete(success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::doInitFinished()
{
    TRACE;
    disconnect(this, SIGNAL(queueProcessed()), this, SLOT(doInitFinished()));
    m_initializing = false;
    if (m_checkFailed) {
        serviceCheckFailed();
        m_checkFailed = false;
    }
}

void ActionQueue::doBarringCancelCompleted(bool success)
{
    TRACE << "m_currentAction" << m_current.type;
    if (m_current.type != CellularAction::None) {
        emit barringCancelComplete(success);
        m_current.clear();
        processQueue();
    }
}

void ActionQueue::playSound()
{
    TRACE << m_currentError;
    if (m_currentError == qtTrId(DcpCall::ServiceConflictError)
            || m_currentError == qtTrId(DcpCall::NoServiceError)
            || m_currentError == qtTrId(DcpCall::CallerIdStatusError)
            || m_currentError == qtTrId(DcpCall::ForwardStatusError))
        Haptics::playEvent(qobject_cast<MWidget *>(parent()));
}

void ActionQueue::doNetworkChanged(bool networkOn)
{
    if (networkOn)
        processQueue();
}

void ActionQueue::reset()
{
    TRACE;
    m_queue.clear();
    m_current.clear();
    delete m_cellular;
    m_cellular = 0;
    m_checkFailed = false;
    m_errors.clear();
}

bool ActionQueue::canUpdate()
{
    if (m_network && m_network->isNetworkOn()) {
        if (static_cast<MWidget *>(parent())->isOnDisplay())
            return !MApplication::instance()->activeWindow()->isInSwitcher();
    }
    return false;
}

void ActionQueue::processErrorNotes()
{
    TRACE << "errorQueue.count()" << m_errors.count();
    if (!m_errors.isEmpty()) {
        if (m_errors.head() == m_currentError) {
            m_errors.dequeue();
            m_currentError = "";
        }
        if (!m_errors.isEmpty()) {
            m_currentError = m_errors.head();
            MBanner *banner = new MBanner();
            banner->setTitle(m_currentError);
            banner->setStyleName("InformationBanner");
            connect(banner, SIGNAL(clicked()), banner, SLOT(disappear()));
            connect(banner, SIGNAL(disappeared()), this, SLOT(processErrorNotes()));
            banner->appear(MSceneWindow::DestroyWhenDone);
            playSound();
        }
    }
}

void ActionQueue::connectToPageAppearedSignal()
{
    TRACE << "----------";
    QGraphicsWidget *widget = static_cast<MWidget *>(parent());
    TRACE << 416 << widget;    // Nokia's __LINE__
    while (widget && !qobject_cast<MApplicationPage *>(widget))
        widget = widget->parentWidget();
    if (widget) {
        disconnect(this, SIGNAL(appeared()), this, SLOT(processQueue()));
        connect(widget, SIGNAL(appeared()), this, SLOT(processQueue()));
        connect(MApplication::instance()->activeWindow(), SIGNAL(switcherExited()), this, SLOT(processQueue()), Qt::UniqueConnection);
    }
}
