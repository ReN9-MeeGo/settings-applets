#include "callcontainer.h"

#include <MButton>
#include <MGConfItem>
#include <MHelpButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include "clirhandler.h"
#include "dcpcall.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "settingsitem.h"

static const QString UncKey = "/system/unc/enable";


void CallContainer::dismissClirWidget()
{
    TRACE;
    m_clirHandler->dismissClirWidget();
}

void CallContainer::retranslateUi()
{
    TRACE;
    if (m_clipItem)
        m_clipItem->setText(qtTrId(DcpCall::ClipText));
    m_clirHandler->retranslateUi();
    m_callWaiting->setTitle(qtTrId(DcpCall::CallWaitingText));
    m_unc->setTitle(qtTrId(DcpCall::UNCText));
    m_forwarding->setTitle(qtTrId(DcpCall::CallForwardingText));
}

void CallContainer::initClirWidget(CellularIfConstants::ClirStatus status, CellularIfConstants::SSError error)
{
    TRACE << status << error;
    m_clirHandler->initClirWidget(status, error);
}

void CallContainer::initClipWidget(bool active, CellularIfConstants::SSError error)
{
    TRACE << active << error;
    if (!active) {
        if (!m_clipItem) {
            m_clipItem = new MLabel(qtTrId(DcpCall::ClipText), this);
            m_clipItem->setObjectName("clipItem");
            m_clipItem->setStyleName("CommonSubTextInverted");
            m_clipItem->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            m_clipItem->setWordWrap(true);
            m_clipItem->setWrapMode(QTextOption::WordWrap);
        }
        if (m_policy->indexOf(m_clipItem) < 0) {
            m_policy->insertItem(ClipIndex, m_clipItem);
            m_clipItem->setVisible(true);
        }
    } else if (m_clipItem) {
        m_policy->removeItem(m_clipItem);
        m_clipItem->setVisible(false);
    }
}

void CallContainer::initCallWaiting()
{
    TRACE;
    if (m_policy->indexOf(m_callWaiting) < 0) {
        m_policy->insertItem(CallWaitingIndex, m_callWaiting);
        m_callWaiting->setVisible(true);
    }
    m_callWaiting->setSpinner(false);
    retranslateUi();
    updateInitPhase(CallWaitingIndex);
}

void CallContainer::removeCallWaiting()
{
    TRACE;
    if (m_callWaiting) {
        m_policy->removeItem(m_callWaiting);
        m_callWaiting->setVisible(false);
        m_callWaiting->setSpinner(false);
        updateInitPhase(CallWaitingIndex);
    } else {
        TRACE << "callWaiting not initialized. Network off?";
    }
}

void CallContainer::callWaitingToggled(bool state)
{
    TRACE << state;
    m_callWaiting->setSpinner(true);
    emit callWidgetToggled(state);
}

void CallContainer::checkStarted()
{
    m_callWaiting->setSpinner(true);
    m_clirHandler->setSearching();
}

void CallContainer::toggleCallWaiting(bool active)
{
    TRACE << active;
    initCallWaiting();
    if (m_callWaiting) {
        disconnect(m_callWaiting->button(), SIGNAL(toggled(bool)), this, SLOT(callWaitingToggled(bool)));
        m_callWaiting->button()->setChecked(active);
        connect(m_callWaiting->button(), SIGNAL(toggled(bool)), this, SLOT(callWaitingToggled(bool)));
        m_callWaiting->setSpinner(false);
    }
}

CallContainer::CallContainer(MWidget *parent) :
    MWidgetController(parent),
    m_clirHandler(0),
    m_clirWidget(0),
    m_clipItem(0),
    m_policy(0),
    m_callWaiting(0),
    m_unc(0),
    m_forwarding(0),
    m_uncConf(0)
{
    setStyleName("CommonContainerInverted");
    TRACE;
    setSizePolicy(sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);

    m_callWaiting = new SettingsItem(SettingsItem::SwitchWithTitle, this);
    m_callWaiting->setObjectName("callWaiting");
    connect(m_callWaiting->button(), SIGNAL(toggled(bool)), this, SLOT(callWaitingToggled(bool)));
    m_initList.append(CallWaitingIndex);

    m_forwarding = new DrillDownListItem(MBasicListItem::SingleTitle, this);
    m_forwarding->setObjectName("ForwardingEntry");
    connect(m_forwarding, SIGNAL(clicked()), this, SIGNAL(forwardingReleased()));

    m_clirHandler = new ClirHandler(this);
    connect(m_clirHandler, SIGNAL(clirChanged()), this, SLOT(clirChanged()));
    m_clirWidget = m_clirHandler->widget();
    m_initList.append(ClirIndex);
    m_initList.append(ClipIndex);

    m_unc = new SettingsItem(SettingsItem::SwitchWithTitle, this);
    m_unc->setObjectName("uplinkNoiseCancellation");
    m_unc->infoButton()->setPageID("CTX_IDUG_MEEGO_NOISE_CANCELLATION.html");
    connect(m_unc->button(), SIGNAL(toggled(bool)), this, SLOT(uncToggled(bool)));
    m_uncConf = new MGConfItem(UncKey, this);
    connect(m_uncConf, SIGNAL(valueChanged()), this, SLOT(uncValueChanged()));
    m_unc->button()->setChecked(m_uncConf->value().toBool());

    m_policy->addItem(m_callWaiting);
    m_policy->addItem(m_unc);
    m_policy->addItem(m_forwarding);
    m_policy->addItem(m_clirWidget);
    m_unc->showButton();
    retranslateUi();
}

void CallContainer::clirChanged()
{
    TRACE;
    MWidgetController *widget = m_clirHandler->widget();
    TRACE << widget;
    if (m_clirWidget != widget) {
        if (m_policy->indexOf(m_clirWidget) > 0)
            m_policy->removeItem(m_clirWidget);
        if (m_clirWidget)
            m_clirWidget->setVisible(false);
        m_clirWidget = widget;
        m_policy->insertItem(ClirIndex, m_clirWidget);
    }
}

void CallContainer::updateInitPhase(CallContainer::WidgetIndex index)
{
    TRACE << "widgets left " << m_initList.count();
    int i = m_initList.indexOf(index);
    if (i >= 0 && i < m_initList.count())
        m_initList.removeAt(i);
    if (m_initList.isEmpty())
        emit initDone();
}

void CallContainer::uncToggled(bool enabled)
{
    m_uncConf->set(enabled);
}

void CallContainer::uncValueChanged()
{
    disconnect(m_unc->button(), SIGNAL(toggled(bool)), this, SLOT(uncToggled(bool)));
    m_unc->button()->setChecked(m_uncConf->value().toBool());
    connect(m_unc->button(), SIGNAL(toggled(bool)), this, SLOT(uncToggled(bool)));
}

CallContainer::~CallContainer()
{
    TRACE;
    delete m_uncConf;
    delete m_unc;
    delete m_callWaiting;
    delete m_clipItem;
}
