#include "calltimerscontainer.h"

#include <MButton>
#include <MGConfItem>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MMessageBox>
#include "datacounters.h"
#include "debug.h"
#include "settingsitem.h"

const char *FORMAT = "yyyy-MM-dd";

static inline MWidgetController *createBackground(QGraphicsItem *parent, const QString &style)
{
    MWidgetController *panel = new MWidgetController(parent);
    panel->setViewType("background");
    panel->setStyleName(style);
    return panel;
}

static inline MWidgetController *createPanel(QGraphicsItem *parent)
{
    return createBackground(parent, "CommonLargePanelInverted");
}

static inline MLayout *createLayout(QGraphicsLayoutItem *parent)
{
    MLayout *layout = new MLayout(parent);
    layout->setContentsMargins(0, 0, 0, 0);
    return layout;
}

CallTimersContainer::CallTimersContainer(QGraphicsItem *parent) :
    MContainer(parent)
{
    TRACE;
    setStyleName("CommonContainerInverted");
    setObjectName("CallTimersContainer");
    createContent();
    m_timers = new CallTimers(this);
    if (m_timers->isValid() && m_timers->callUpdateTime() != 1)
        m_timers->setCallUpdateTime(1);
    connect(m_timers, SIGNAL(timersUpdated(CallTimers::CallTimersInfo)), this, SLOT(updateTimers(CallTimers::CallTimersInfo)));
    m_resetDateConf = new MGConfItem("/cellui/settings/calltimers/reset_date", this);
    connect(m_resetDateConf, SIGNAL(valueChanged()), this, SLOT(resetDateChanged()));
    resetDateChanged();
}

void CallTimersContainer::clearTimers()
{
    TRACE << m_resetDateConf->value();
    MMessageBox *box = new MMessageBox(qtTrId(DataCounters::Reset), qtTrId(DataCounters::CallTimersConfirm), M::YesButton | M::NoButton);
    connect(box, SIGNAL(accepted()), this, SLOT(clearTimersAccepted()));
    box->appear(MSceneWindow::DestroyWhenDone);
}

void CallTimersContainer::resetDateChanged()
{
    TRACE << m_resetDateConf->value();
    if (m_resetDateConf->value().isNull())
        m_resetDate = QDateTime();
    else
        m_resetDate = QDateTime::fromString(m_resetDateConf->value().toString(), FORMAT);
    retranslateUi();
}

void CallTimersContainer::retranslateUi()
{
    setTitle(qtTrId(DataCounters::CallTimersTitle));
    m_dialled->setTitle(qtTrId(DataCounters::CallTimersDialled));
    m_received->setTitle(qtTrId(DataCounters::CallTimersReceived));
    m_all->setTitle(qtTrId(DataCounters::CallTimersAll));
    m_resetItem->setTitle(qtTrId(DataCounters::LastResetText));
    m_resetButton->setText(qtTrId(DataCounters::ResetText));
    if (m_resetDate.isValid()) {
        MLocale locale;
        QString date = locale.formatDateTime(m_resetDate, MLocale::DateMedium, MLocale::TimeNone);
        m_resetItem->setSubtitle(date);
    } else {
        m_resetItem->setSubtitle(qtTrId(DataCounters::DefaultResetDate));
    }
    updateTimers();
}

void CallTimersContainer::updateTimers()
{
    if (m_timers->isValid()) {
        updateTimers(m_timers->timers());
    } else {
        m_dialled->setSubtitle("");
        m_received->setSubtitle("");
        m_all->setSubtitle("");
    }
}

void CallTimersContainer::updateTimers(CallTimers::CallTimersInfo info)
{
    TRACE << m_timers;
    m_dialled->setSubtitle(MLocale().toLocalizedNumbers(QString("%1:%2:%3")
            .arg(info.dialled / 3600, 2, 10, QLatin1Char('0'))
            .arg((info.dialled % 3600) / 60, 2, 10, QLatin1Char('0'))
            .arg(info.dialled % 60, 2, 10, QLatin1Char('0'))));
    m_received->setSubtitle(MLocale().toLocalizedNumbers(QString("%1:%2:%3")
            .arg(info.received / 3600, 2, 10, QLatin1Char('0'))
            .arg((info.received % 3600) / 60, 2, 10, QLatin1Char('0'))
            .arg(info.received % 60, 2, 10, QLatin1Char('0'))));
    m_all->setSubtitle(MLocale().toLocalizedNumbers(QString("%1:%2:%3")
            .arg(info.total / 3600, 2, 10, QLatin1Char('0'))
            .arg((info.total % 3600) / 60, 2, 10, QLatin1Char('0'))
            .arg(info.total % 60, 2, 10, QLatin1Char('0'))));
}

void CallTimersContainer::clearTimersAccepted()
{
    if (m_timers->isValid()) {
        m_timers->clearTimers();
        m_resetDateConf->set(QDateTime::currentDateTime().toString(FORMAT));
    }
}

void CallTimersContainer::createContent()
{
    MLayout *layout = createLayout(centralWidget());
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    m_dialled = new SettingsItem(SettingsItem::TitleWithSubtitle, centralWidget());
    m_dialled->setObjectName("timersDialed");
    m_received = new SettingsItem(SettingsItem::TitleWithSubtitle, centralWidget());
    m_received->setObjectName("timersReceived");
    m_all = new SettingsItem(SettingsItem::TitleWithSubtitle, centralWidget());
    m_all->setObjectName("timersAll");
    m_resetItem = new SettingsItem(SettingsItem::TitleWithSubtitle, centralWidget());
    m_resetItem->setObjectName("timersResetDate");
    m_resetButton = new MButton(centralWidget());
    m_resetButton->setStyleName("CommonListButtonInverted");
    m_resetButton->setObjectName("timersResetBtn");
    connect(m_resetButton, SIGNAL(clicked()), this, SLOT(clearTimers()));
    policy->addItem(m_dialled);
    policy->addItem(m_received);
    policy->addItem(m_all);
    policy->addItem(resetWidget());
}

MWidgetController *CallTimersContainer::resetWidget()
{
    MWidgetController *panel = createPanel(0);
    MLayout *layout = new MLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Horizontal);
    policy->addItem(m_resetItem, Qt::AlignLeft);
    policy->addItem(m_resetButton, Qt::AlignRight | Qt::AlignVCenter);
    return panel;
}
