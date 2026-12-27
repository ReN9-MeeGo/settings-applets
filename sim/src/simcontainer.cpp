#include "simcontainer.h"

#include <MButton>
#include <QCoreApplication>
#include <QGraphicsLinearLayout>
#include "dcpsim.h"
#include "debug.h"

void SimContainer::showErrorItem(const QString &text)
{
    TRACE << text;
    if (text.isEmpty()) {
        removeItem(m_errorItem);
        if (m_errorItem)
            m_errorItem->setText("");
    } else {
        showActivateSimItem(false);
        showUnlockSimItem(false);
        showPinRequestItem(false);
        if (!m_errorItem) {
            m_errorItem = new InfoWidget(this);
            m_errorItem->setVisible(false);
            m_errorItem->setObjectName("SimErrorItem");
        }
        m_errorItem->setText(text);
#ifndef NON_MATCHING
        // sic: the activate item, which is never in the layout here
        if (itemIndex(m_activateItem) < 0)
#else
        if (itemIndex(m_errorItem) < 0)
#endif
            m_layout->addItem(m_errorItem);
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents | QEventLoop::ExcludeSocketNotifiers, 500);
        m_errorItem->setVisible(true);
    }
}

void SimContainer::showActivateSimItem(bool show)
{
    TRACE << show;
    if (!show) {
        removeItem(m_activateItem);
        return;
    }
    showUnlockSimItem(false);
    showPinRequestItem(false);
    removeItem(m_errorItem);
    if (m_errorItem)
        m_errorItem->setText("");
    if (!m_activateItem) {
        m_activateItem = new DrillDownListItem(MBasicListItem::SingleTitle, this);
        m_activateItem->setObjectName("SimActivateSimItem");
        connect(m_activateItem, SIGNAL(clicked()), this, SIGNAL(activationRequested()));
    }
    if (itemIndex(m_activateItem) < 0)
        m_layout->insertItem(0, m_activateItem);
    QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents | QEventLoop::ExcludeSocketNotifiers, 500);
    m_activateItem->setVisible(true);
    retranslateUi();
}

void SimContainer::showUnlockSimItem(bool show)
{
    TRACE << show;
    if (!show) {
        removeItem(m_unlockItem);
        return;
    }
    if (!m_unlockItem) {
        m_unlockItem = new DrillDownListItem(MBasicListItem::SingleTitle, this);
        m_unlockItem->setVisible(false);
        m_unlockItem->setObjectName("SimUnlockSimItem");
        connect(m_unlockItem, SIGNAL(clicked()), this, SIGNAL(unlockRequested()));
    }
    if (itemIndex(m_unlockItem) < 0)
        m_layout->insertItem(0, m_unlockItem);
    QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents | QEventLoop::ExcludeSocketNotifiers, 500);
    m_unlockItem->setVisible(true);
    retranslateUi();
}

void SimContainer::showPinRequestItem(bool show)
{
    TRACE << show;
    if (!show) {
        removeItem(m_pinRequestItem);
        removeItem(m_changePinItem);
        return;
    }
    if (!m_pinRequestItem) {
        m_pinRequestItem = new SettingsItem(SettingsItem::SwitchWithTitle, this);
        m_pinRequestItem->setVisible(false);
        m_pinRequestItem->setObjectName("SimPinRequestItem");
        m_pinRequestItem->button()->setCheckable(true);
        connect(m_pinRequestItem->button(), SIGNAL(toggled(bool)), this, SIGNAL(pinRequestToggled(bool)));
    }
    if (!m_changePinItem) {
        m_changePinItem = new DrillDownListItem(MBasicListItem::SingleTitle, this);
        m_changePinItem->setVisible(false);
        m_changePinItem->setObjectName("SimPinChangeItem");
        connect(m_changePinItem, SIGNAL(clicked()), this, SIGNAL(changePinRequested()));
    }
    if (itemIndex(m_pinRequestItem) < 0)
        m_layout->addItem(m_pinRequestItem);
    if (itemIndex(m_changePinItem) < 0)
        m_layout->addItem(m_changePinItem);
    QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents | QEventLoop::ExcludeSocketNotifiers, 500);
    m_pinRequestItem->setVisible(true);
    m_pinRequestItem->showButton();
    retranslateUi();
}

SimContainer::SimContainer(MWidget *parent) :
    MWidgetController(parent),
    m_errorItem(0),
    m_activateItem(0),
    m_unlockItem(0),
    m_changePinItem(0),
    m_pinRequestItem(0)
{
    TRACE;
    setStyleName("CommonContainerInverted");
    m_layout = new QGraphicsLinearLayout(Qt::Vertical, this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
}

SimContainer::~SimContainer()
{
    TRACE;
    delete m_errorItem;
    delete m_changePinItem;
    delete m_pinRequestItem;
    delete m_unlockItem;
    delete m_activateItem;
}

void SimContainer::retranslateUi()
{
    if (m_pinRequestItem)
        m_pinRequestItem->setTitle(qtTrId(DcpSim::PinCodeRequestText));
    if (m_changePinItem)
        m_changePinItem->setTitle(qtTrId(DcpSim::ChangePinText));
    if (m_unlockItem)
        m_unlockItem->setTitle(qtTrId(DcpSim::UnlockSimText));
    if (m_activateItem)
        m_activateItem->setTitle(qtTrId(DcpSim::ActivateSimCardText));
}

void SimContainer::setPinRequestState(bool enabled)
{
    if (m_pinRequestItem && itemIndex(m_pinRequestItem) >= 0) {
        m_pinRequestItem->button()->blockSignals(true);
        m_pinRequestItem->button()->setChecked(enabled);
        m_pinRequestItem->button()->blockSignals(false);
    }
    if (m_changePinItem && itemIndex(m_changePinItem) >= 0)
        m_changePinItem->setVisible(enabled);
}

bool SimContainer::pinSwitchState()
{
    if (m_pinRequestItem)
        return m_pinRequestItem->button()->isChecked();
    return false;
}

void SimContainer::removeItem(MWidget *item)
{
    int index = itemIndex(item);
    if (m_layout && index >= 0) {
        item->setVisible(false);
        m_layout->removeAt(index);
    }
}

int SimContainer::itemIndex(MWidget *item)
{
    if (m_layout && item) {
        for (int i = 0; i < m_layout->count(); ++i) {
            if (item == m_layout->itemAt(i))
                return i;
        }
    }
    return -1;
}
