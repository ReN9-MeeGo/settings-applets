#include "forwardingwidget.h"

#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MSeparator>
#include "actionqueue.h"
#include "dcpcall.h"
#include "debug.h"
#include "forwardingcontainer.h"

static inline MLabel *createHeader(QGraphicsItem *parent, const QString &name)
{
    MLabel *label = new MLabel(parent);
    label->setStyleName("CommonHeaderInverted");
    label->setObjectName(name);
    label->setSizePolicy(label->sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    return label;
}

static inline MSeparator *createHeaderDivider(QGraphicsItem *parent)
{
    MSeparator *separator = new MSeparator(parent);
    separator->setStyleName("CommonHeaderDividerInverted");
    return separator;
}
void ForwardingWidget::doInitFinished()
{
    TRACE;
    disconnect(m_actions, SIGNAL(queueProcessed()), this, SLOT(doInitFinished()));
    setProgressIndicatorVisible(false);
    m_initRunning = false;
}

void ForwardingWidget::checkConditionalDivertStates()
{
    TRACE;
    m_actions->checkConditionalDiverts();
}

bool ForwardingWidget::back()
{
    TRACE;
    return DcpWidget::back();
}

void ForwardingWidget::doDeactivateDivert(CellularAction::DivertType divertType)
{
    TRACE;
    m_actions->setDivert(divertType, false, "", 0);
}

void ForwardingWidget::checkUnconditionalDivertState()
{
    TRACE;
    m_actions->checkDivert(CellularAction::Unconditional);
}

void ForwardingWidget::doActivateCompleted(bool success, CellularAction action)
{
    TRACE;
    if (success) {
        m_container->updateItem(action.divertType, true, action.number, 0, false);
    } else {
        m_container->clearDivertNumber(action.divertType);
        m_actions->checkDivert(action.divertType);
    }
}

void ForwardingWidget::doCancelCompleted(bool success, CellularAction action)
{
    TRACE;
    if (success) {
        m_container->updateItem(action.divertType, false, "", 0, true);
    } else {
        if (action.divertType == CellularAction::Unconditional)
            m_container->hideConditionalItems(true);
        m_actions->checkDivert(action.divertType);
    }
}

void ForwardingWidget::doCheckCompleted(CellularAction::DivertType divertType, bool active, const QString &number, int delay, bool success)
{
    TRACE << divertType << active << number << delay << success;
    if (success) {
        m_container->updateItem(divertType, active, number, delay, false);
    } else {
        if (divertType == CellularAction::Unconditional) {
            m_container->checkConditionalDiverts();
            m_container->hideConditionalItems(false);
        }
        m_container->removeItem(divertType);
    }
}

void ForwardingWidget::doActivateDivert(CellularAction::DivertType divertType, const QString &number, int delay)
{
    TRACE << divertType;
    if (divertType == CellularAction::Unconditional)
        m_actions->clearQueue();
    m_actions->setDivert(divertType, true, MLocale::toLatinNumbers(number), delay);
}

void ForwardingWidget::initActions()
{
    TRACE;
    if (!m_actions) {
        m_actions = new ActionQueue(this);
        connect(m_actions, SIGNAL(forwardingCheckComplete(CellularAction::DivertType, bool, QString, int, bool)),
                this, SLOT(doCheckCompleted(CellularAction::DivertType, bool, QString, int, bool)));
        connect(m_actions, SIGNAL(forwardingActivateComplete(bool, CellularAction)), this, SLOT(doActivateCompleted(bool, CellularAction)));
        connect(m_actions, SIGNAL(forwardingCancelComplete(bool, CellularAction)), this, SLOT(doCancelCompleted(bool, CellularAction)));
    }
}

ForwardingWidget::ForwardingWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_policy(0),
    m_container(0),
    m_actions(0)
{
    TRACE;
    setReferer(1);
    m_header = createHeader(this, "headerLabel");
    m_container = new ForwardingContainer(this);
    m_container->createItems();
    initActions();
    doInitStarted();
    connect(m_container, SIGNAL(itemDeactivated(CellularAction::DivertType)),
            this, SLOT(doDeactivateDivert(CellularAction::DivertType)));
    connect(m_container, SIGNAL(itemActivated(CellularAction::DivertType, QString, int)),
            this, SLOT(doActivateDivert(CellularAction::DivertType, QString, int)));
    connect(m_container, SIGNAL(initFailed()), m_actions, SLOT(serviceCheckFailed()), Qt::QueuedConnection);
    connect(m_container, SIGNAL(checkConditionalDivertStates()), m_actions, SLOT(checkConditionalDiverts()));
    connect(m_container, SIGNAL(checkUnconditionalDivertState()), this, SLOT(checkUnconditionalDivertState()), Qt::QueuedConnection);
    connect(this, SIGNAL(initContainer()), m_container, SLOT(checkUnconditionalDivert()), Qt::QueuedConnection);

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    policy->addItem(m_header);
    policy->addItem(createHeaderDivider(this));
    policy->addItem(m_container);
    retranslateUi();
    emit initContainer();
}

void ForwardingWidget::retranslateUi()
{
    m_header->setText(qtTrId(DcpCall::CallForwardingText));
}

void ForwardingWidget::doInitStarted()
{
    TRACE;
    m_initRunning = true;
    connect(m_actions, SIGNAL(queueProcessed()), this, SLOT(doInitFinished()), Qt::UniqueConnection);
    setProgressIndicatorVisible(true);
}
