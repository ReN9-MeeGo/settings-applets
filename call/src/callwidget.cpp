#include "callwidget.h"

#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include "actionqueue.h"
#include "callcontainer.h"
#include "dcpcall.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "infowidget.h"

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
void CallWidget::initCellularIf()
{
    m_actions->initCellularIf();
}

void CallWidget::setCallWaiting(bool active)
{
    TRACE;
    if (m_callContainer)
        m_callContainer->toggleCallWaiting(active);
}

void CallWidget::doWaitingCheckComplete(bool active, bool success)
{
    TRACE << active << success;
    if (m_callContainer) {
        if (!success)
            WARNING << "Check failed!! Show call waiting anyway, just mark as" << active;
        m_callContainer->toggleCallWaiting(active);
    } else {
        TRACE << "callContainer" << m_callContainer;
    }
}

void CallWidget::doCallWidgetToggled(bool state)
{
    TRACE;
    m_actions->setWaiting(state);
}

void CallWidget::pinQueryDone(bool ok)
{
    TRACE << ok;
}

QString CallWidget::infoText()
{
    QString text = "";
    switch (m_status) {
    case SimChecker::Rejected:
    case SimChecker::NotReady:
        text = qtTrId(DcpCall::SimErrorText);
        break;
    case SimChecker::NoSim:
        text = qtTrId(DcpCall::NoSimInfo);
        break;
    case SimChecker::Offline:
        text = qtTrId(DcpCall::FlightModeText);
        break;
    case SimChecker::CodeRequired:
    case SimChecker::Ready:
    case SimChecker::SimLocked:
        break;
    }
    return text;
}

void CallWidget::doWaitingActivateComplete(bool success)
{
    TRACE;
    setCallWaiting(success);
}

CallWidget::CallWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_policy(0),
    m_header(0),
    m_callContainer(0),
    m_infoWidget(0),
    m_simItem(0),
    m_simChecker(0),
    m_actions(0),
    m_status(SimChecker::Status(-1)),
    m_pinQuery(0),
    m_initRunning(false)
{
    TRACE;
    setReferer(0);
    initActions();
    doInitStarted();

    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);
    setLayout(layout);

    m_header = createHeader(this, "headerLabel");
    m_policy->addItem(m_header);
    m_policy->addItem(createHeaderDivider(this));
    retranslateUi();

    m_simChecker = new SimChecker(this);
    connect(m_simChecker, SIGNAL(statusChange(SimChecker::Status)),
            this, SLOT(updateContainers(SimChecker::Status)), Qt::QueuedConnection);
}

void CallWidget::activateSimPressed()
{
    TRACE;
    if (!m_pinQuery) {
        m_pinQuery = new QDBusInterface("com.nokia.cellui.pin", "/com/nokia/cellui/pin",
                                        "com.nokia.cellui.pin.PinCodeQuery", QDBusConnection::systemBus(), this);
        connect(m_pinQuery, SIGNAL(PinQueryDone(bool)), this, SLOT(pinQueryDone(bool)));
    }
    if (m_pinQuery->isValid())
        m_pinQuery->call("LaunchPinQuery", QString("PIN"));
    else
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
}

void CallWidget::retranslateUi()
{
    m_header->setText(qtTrId(DcpCall::CallText));
    if (m_simItem)
        m_simItem->setTitle(qtTrId(DcpCall::ActivateSimText));
    if (m_infoWidget)
        m_infoWidget->setText(infoText());
}

void CallWidget::forwardingPressed()
{
    TRACE;
    changeWidget(1);
}

void CallWidget::doWaitingCancelComplete(bool success)
{
    TRACE;
    setCallWaiting(!success);
}

void CallWidget::doInitStarted()
{
    TRACE;
    m_initRunning = true;
    connect(this, SIGNAL(initFinished()), this, SLOT(doInitFinished()), Qt::UniqueConnection);
    setProgressIndicatorVisible(true);
}

MWidget *CallWidget::infoWidget()
{
    TRACE;
    if (!m_infoWidget) {
        m_infoWidget = new InfoWidget(this);
        m_infoWidget->setObjectName("CallInfoWidget");
    }
    return m_infoWidget;
}

void CallWidget::barringPressed()
{
    TRACE;
    changeWidget(2);
}

void CallWidget::updateCallContainer()
{
    TRACE << m_callContainer;
    if (!m_callContainer) {
        m_callContainer = new CallContainer(this);
        connect(m_callContainer, SIGNAL(callWidgetToggled(bool)), this, SLOT(doCallWidgetToggled(bool)));
        connect(m_callContainer, SIGNAL(forwardingReleased()), this, SLOT(forwardingPressed()));
        connect(this, SIGNAL(initContainers()), m_callContainer, SLOT(checkStarted()), Qt::QueuedConnection);
        connect(m_actions, SIGNAL(clirCheckComplete(CellularIfConstants::ClirStatus, CellularIfConstants::SSError)),
                m_callContainer, SLOT(initClirWidget(CellularIfConstants::ClirStatus,CellularIfConstants::SSError)));
        connect(m_actions, SIGNAL(clipCheckComplete(bool, CellularIfConstants::SSError)),
                m_callContainer, SLOT(initClipWidget(bool,CellularIfConstants::SSError)));
    }
    m_policy->addItem(m_callContainer);
    m_callContainer->setVisible(true);
    m_actions->checkCallSettings();
    emit initContainers();
}

void CallWidget::initActions()
{
    TRACE;
    if (!m_actions) {
        m_actions = new ActionQueue(this);
        connect(m_actions, SIGNAL(waitingCheckComplete(bool, bool)), this, SLOT(doWaitingCheckComplete(bool, bool)));
        connect(m_actions, SIGNAL(waitingActivateComplete(bool)), this, SLOT(doWaitingActivateComplete(bool)));
        connect(m_actions, SIGNAL(waitingCancelComplete(bool)), this, SLOT(doWaitingCancelComplete(bool)));
        connect(m_actions, SIGNAL(queueProcessed()), this, SIGNAL(initFinished()));
    }
}

MWidget *CallWidget::simItem()
{
    TRACE;
    if (!m_simItem) {
        m_simItem = new DrillDownListItem(MBasicListItem::SingleTitle, this);
        m_simItem->setObjectName("CallSimItem");
        connect(m_simItem, SIGNAL(clicked()), this, SLOT(activateSimPressed()));
    }
    return m_simItem;
}

void CallWidget::updateContainers(SimChecker::Status s)
{
    TRACE << "New status:" << s << "old:" << m_status;
    SimChecker::Status old = m_status;
    if (s == old)
        return;
    m_status = s;
    // counts up while it removes, so every other item stays
    for (int i = 2; i < m_policy->count(); i++) {
        QGraphicsLayoutItem *item = m_policy->itemAt(i);
        m_policy->removeItem(item);
        item->graphicsItem()->setVisible(false);
    }
    if (s == SimChecker::Ready) {
        doInitStarted();
        updateCallContainer();
    } else {
        if (s == SimChecker::CodeRequired || s == SimChecker::SimLocked) {
            m_policy->addItem(simItem());
            simItem()->setVisible(true);
        } else {
            m_policy->addItem(infoWidget());
            infoWidget()->setVisible(true);
        }
        if (m_callContainer)
            m_callContainer->dismissClirWidget();
        m_actions->reset();
        changeWidget(0);
        emit initFinished();
    }
    retranslateUi();
}

void CallWidget::doInitFinished()
{
    TRACE;
    disconnect(this, 0, this, SLOT(doInitFinished()));
    setProgressIndicatorVisible(false);
    m_initRunning = false;
}
