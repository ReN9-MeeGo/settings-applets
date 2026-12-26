#include "networkmodehandler.h"

#include <MComboBox>
#include "dcpnetwork.h"
#include "debug.h"
#include "settingsitem.h"

void NetworkModeHandler::refresh()
{
    refresh(m_radioAccess->mode());
}

NetworkModeHandler::NetworkModeHandler(QObject *parent) :
    QObject(parent),
    m_radioAccess(0),
    m_modeWidget(0)
{
    TRACE;
    m_radioAccess = new RadioAccess(this);
    m_registration = new NetworkRegistration(this);
    m_modeIndexes.insert(RadioAccess::DualMode, 0);
    m_modeIndexes.insert(RadioAccess::OnlyThreeG, 1);
    m_modeIndexes.insert(RadioAccess::OnlyTwoG, 2);
    refresh();
    connect(m_radioAccess, SIGNAL(modeChanged(int)), this, SLOT(modeValueChanged(int)));
}

bool NetworkModeHandler::forcedMode()
{
    return forcedMode(m_radioAccess->mode());
}

NetworkModeHandler::~NetworkModeHandler()
{
    TRACE;
    delete m_combo;
    delete m_item;
}

void NetworkModeHandler::modeValueChanged(int value)
{
    TRACE << value;
    disconnect(this, 0, this, SLOT(modeIndexChanged(int)));
    refresh(RadioAccess::Mode(value));
    emit networkModeChanged();
}

void NetworkModeHandler::refresh(Cellular::RadioAccess::Mode mode)
{
    TRACE << mode;
    if (forcedMode(mode)) {
        if (!m_item) {
            m_item = new SettingsItem(SettingsItem::TitleWithSubtitle);
            m_item->setObjectName("NetworkModeItem");
        }
        m_modeWidget = m_item;
        delete m_combo;
        m_combo = 0;
    } else {
        if (!m_combo) {
            m_combo = new MComboBox();
            m_combo->setStyleName("CommonComboBoxInverted");
            m_combo->setObjectName("NetworkModeCombo");
            m_combo->addItems(QStringList() << qtTrId(DcpNetwork::DualText)
                                            << qtTrId(DcpNetwork::ThreeGText)
                                            << qtTrId(DcpNetwork::GSMText));
            connect(this, SIGNAL(closeCombo()), m_combo, SLOT(dismiss()), Qt::QueuedConnection);
        }
        m_modeWidget = m_combo;
        m_combo->setCurrentIndex(m_modeIndexes.value(mode));
        connect(m_combo, SIGNAL(currentIndexChanged(int)), this, SLOT(modeIndexChanged(int)), Qt::UniqueConnection);
        delete m_item;
        m_item = 0;
    }
    retranslateUi();
}

void NetworkModeHandler::retranslateUi()
{
    if (m_combo) {
        m_combo->setTitle(qtTrId(DcpNetwork::NetworkModeText));
        m_combo->setItemText(0, qtTrId(DcpNetwork::DualText));
        m_combo->setItemText(1, qtTrId(DcpNetwork::ThreeGText));
        m_combo->setItemText(2, qtTrId(DcpNetwork::GSMText));
    }
    if (m_item) {
        m_item->setTitle(qtTrId(DcpNetwork::NetworkModeText));
        m_item->setSubtitle(qtTrId(DcpNetwork::DualText));
    }
}

void NetworkModeHandler::disableChanges(bool disable)
{
    TRACE << "current:" << (m_combo && !m_combo->isEnabled()) << "new:" << disable;
    if (disable)
        dismissModeWidget();
    if (m_combo)
        m_combo->setEnabled(!disable);
}

void NetworkModeHandler::dismissModeWidget()
{
    TRACE;
    emit closeCombo();
}

void NetworkModeHandler::modeIndexChanged(int value)
{
    bool enabled = false;
    if (m_combo)
        enabled = m_combo->isEnabled();
    TRACE << m_modeIndexes.key(value) << "-" << m_combo->currentText() << "enabled:" << enabled;
    if (enabled)
        m_radioAccess->setMode(m_modeIndexes.key(value));
}

bool NetworkModeHandler::forcedMode(Cellular::RadioAccess::Mode mode)
{
    return mode == RadioAccess::Unknown || mode == RadioAccess::ForcedDualMode;
}


