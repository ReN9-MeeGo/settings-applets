#include "networkcontainer.h"

#include <MLayout>
#include <MLinearLayoutPolicy>
#include "dcpnetwork.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "networkcellwidget.h"
#include "networkmodehandler.h"
#include "settingsitem.h"

static inline MLayout *createLayout()
{
    MLayout *layout = new MLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    return layout;
}

NetworkContainer::NetworkContainer(MWidget *parent) :
    MContainer(parent),
    m_modeHandler(0),
    m_selectionItem(0),
    m_registration(0)
{
    setStyleName("CommonContainerInverted");
    TRACE;
    TRACE << "NetworkModeHandler";
    m_modeHandler = new NetworkModeHandler(this);
    connect(m_modeHandler, SIGNAL(networkModeChanged()), this, SLOT(showModeWidget()));
    connect(this, SIGNAL(disableChanges(bool)), this, SLOT(doDisableChanges(bool)));
    connect(this, SIGNAL(disableChanges(bool)), m_modeHandler, SLOT(disableChanges(bool)));
    m_registration = new NetworkRegistration(this);
    connect(m_registration, SIGNAL(modeChanged(int)), this, SLOT(selectionChanged(int)));
    MLayout *layout = createLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    centralWidget()->setLayout(layout);
    m_policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    m_policy->setSpacing(0);
    m_policy->addItem(new NetworkCellWidget(this));
    layout->setPolicy(m_policy);
    refresh();
}

NetworkContainer::~NetworkContainer()
{
    TRACE;
}

void NetworkContainer::refresh()
{
    TRACE;
    updateSelectionWidget();
    m_modeHandler->refresh();
    showModeWidget();
    retranslateUi();
}

void NetworkContainer::showModeWidget()
{
    TRACE << "widget at:" << m_policy->indexOf(m_modeWidget);
    QGraphicsWidget *widget = m_modeHandler->modeWidget();
    if (widget != m_modeWidget) {
        m_policy->removeItem(m_modeWidget);
        if (m_modeWidget)
            m_modeWidget->setVisible(false);
        m_modeWidget = widget;
    }
    if (m_modeWidget && m_policy->indexOf(m_modeWidget) < 0) {
        m_policy->insertItem(1, m_modeWidget);
        m_modeWidget->setVisible(true);
    }
}

void NetworkContainer::selectionChanged(int mode)
{
    TRACE << mode;
    updateSelectionWidget();
    retranslateUi();
}

void NetworkContainer::updateSelectionWidget()
{
    TRACE << "at position:" << m_policy->indexOf(m_selectionItem) << m_registration->mode();
    if ((qobject_cast<DrillDownListItem *>(m_selectionItem) && forcedSelection())
        || (qobject_cast<SettingsItem *>(m_selectionItem) && !forcedSelection())) {
        m_policy->removeItem(m_selectionItem);
        delete m_selectionItem;
        m_selectionItem = 0;
    }
    if (!m_selectionItem) {
        if (forcedSelection()) {
            m_selectionItem = new SettingsItem(SettingsItem::TitleWithSubtitle, this);
        } else {
            m_selectionItem = new DrillDownListItem(MBasicListItem::TitleWithSubtitle, this);
            connect(m_selectionItem, SIGNAL(clicked()), this, SIGNAL(selectionButtonReleased()));
        }
    }
    if (m_policy->indexOf(m_selectionItem) < 0) {
        m_policy->insertItem(0, m_selectionItem);
        m_selectionItem->setVisible(true);
    }
}

void NetworkContainer::retranslateUi()
{
    setTitle(qtTrId(DcpNetwork::GeneralText));
    if (DrillDownListItem *item = qobject_cast<DrillDownListItem *>(m_selectionItem)) {
        item->setTitle(qtTrId(DcpNetwork::NetworkSelectionText));
        if (manualSelectionInUse())
            item->setSubtitle(qtTrId(DcpNetwork::ManualText));
        else
            item->setSubtitle(qtTrId(DcpNetwork::AutomaticText));
    } else if (SettingsItem *item = qobject_cast<SettingsItem *>(m_selectionItem)) {
        item->setTitle(qtTrId(DcpNetwork::NetworkSelectionText));
        item->setSubtitle(qtTrId(DcpNetwork::AutomaticText));
    }
    m_modeHandler->retranslateUi();
}

bool NetworkContainer::manualSelectionInUse()
{
    return m_registration->mode() == NetworkRegistration::Manual;
}

bool NetworkContainer::forcedSelection()
{
    return m_registration->mode() == NetworkRegistration::ForcedAutomatic
        || m_registration->mode() == NetworkRegistration::UnknownMode;
}

void NetworkContainer::setVisible(bool visible)
{
    if (!visible)
        m_modeHandler->dismissModeWidget();
    MContainer::setVisible(visible);
}

void NetworkContainer::doDisableChanges(bool disable)
{
    m_selectionItem->setEnabled(!disable);
}
