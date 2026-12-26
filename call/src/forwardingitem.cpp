#include "forwardingitem.h"

#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>
#include <MSeparator>
#include "dcpcall.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "settingsitem.h"

ForwardingItem::~ForwardingItem()
{
    TRACE;
}

ForwardingItem::ForwardingItem(QGraphicsItem *parent) :
    MWidget(parent),
    m_numberItem(0),
    m_switchItem(0),
    m_policy(0),
    m_delay(0),
    m_lastAction(NoAction)
{
    TRACE;
    createLayout();
    retranslateUi();
    connect(m_switchItem->button(), SIGNAL(toggled(bool)), this, SLOT(onWidgetToggled(bool)));
    connect(m_numberItem, SIGNAL(clicked()), this, SLOT(onNumberContentItemClicked()));
}

void ForwardingItem::createLayout()
{
    TRACE;
    MLayout *layout = new MLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);
    m_switchItem = new SettingsItem(SettingsItem::SwitchWithTitle, this);
    m_numberItem = new DrillDownListItem(MBasicListItem::TitleWithSubtitle, this);
    m_numberItem->setTitle(qtTrId(DcpCall::PhoneNumberText));
    m_numberItem->setSubtitle("");
    m_policy->addItem(m_switchItem);
    MSeparator *separator = new MSeparator(this);
    separator->setStyleName("CommonItemDividerInverted");
    m_policy->addItem(separator);
    showNumberContentItem(false);
}

void ForwardingItem::update(bool active, QString number)
{
    TRACE << active << number;
    MLocale locale;
    disconnect(m_switchItem->button(), SIGNAL(toggled(bool)), this, SLOT(onWidgetToggled(bool)));
    m_switchItem->button()->setChecked(active);
    connect(m_switchItem->button(), SIGNAL(toggled(bool)), this, SLOT(onWidgetToggled(bool)));
    m_numberItem->setSubtitle(locale.toLocalizedNumbers(number));
    showNumberContentItem(active);
    retranslateUi();
}

void ForwardingItem::setLabel(const QString &label)
{
    TRACE << label;
    m_switchItem->setTitle(label);
}

void ForwardingItem::showSpinner(bool show)
{
    TRACE << show;
    if (show)
        showNumberContentItem(false);
    m_switchItem->setSpinner(show);
}

void ForwardingItem::showNumberContentItem(bool show)
{
    TRACE << show;
    if (show) {
        if (m_policy->indexOf(m_numberItem) < 0)
            m_policy->insertItem(m_policy->count() - 1, m_numberItem);
    } else {
        m_policy->removeItem(m_numberItem);
    }
    m_numberItem->setVisible(show);
}

QString ForwardingItem::numberContentItemText()
{
    TRACE;
    return MLocale::toLatinNumbers(m_numberItem->subtitle());
}

void ForwardingItem::clearNumberContentItemText()
{
    TRACE;
    m_numberItem->setSubtitle("");
}

void ForwardingItem::onWidgetToggled(bool checked)
{
    TRACE << checked;
    m_lastAction = checked ? SwitchedOn : SwitchedOff;
    emit widgetToggled(checked);
}

void ForwardingItem::onNumberContentItemClicked()
{
    TRACE;
    m_lastAction = NumberClicked;
    emit numberContentItemClicked();
}

void ForwardingItem::retranslateUi()
{
    TRACE;
    m_numberItem->setTitle(qtTrId(DcpCall::PhoneNumberText));
}

bool ForwardingItem::switchState()
{
    return m_switchItem->button()->isChecked();
}

void ForwardingItem::setDelay(int delay)
{
    m_delay = delay;
}

int ForwardingItem::delay()
{
    return m_delay;
}

ForwardingItem::Action ForwardingItem::lastAction()
{
    return m_lastAction;
}
