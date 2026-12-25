#include "networkdatacontainer.h"

#include <MButton>
#include <MComboBox>
#include <QGraphicsLinearLayout>
#include "dcpnetwork.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "switchitem.h"

#define RESTRICTED_HELP_PAGE "CTX_IDUG_MEEGO_CONN_RESTRICT.html"

// values of the roaming permission; the names are guesses
enum {
    AlwaysAsk = 0,
    AlwaysAllow = 1,
    NeverAllow = 2
};

NetworkDataContainer::NetworkDataContainer(MWidget *parent) :
    MContainer(parent),
    m_storage(0),
    m_roamingCombo(0),
    m_bgNormal(0),
    m_bgRoaming(0),
    m_countersItem(0)
{
    setStyleName("CommonContainerInverted");
    TRACE;
    m_storage = new StorageIf(QList<StorageKeys::KeyId>() << StorageKeys::RoamingPermission
                                                          << StorageKeys::RestrictedMode
                                                          << StorageKeys::RestrictedModeRoaming, this);
    connect(m_storage, SIGNAL(valueChanged(int, QVariant)), this, SLOT(gconfValueChanged(int, QVariant)));
    m_storage->blockSignals(true);
    createContent();
    m_storage->blockSignals(false);
    retranslateUi();
}

void NetworkDataContainer::createContent()
{
    TRACE;
    m_roamingCombo = new MComboBox(centralWidget());
    m_roamingCombo->setStyleName("CommonComboBoxInverted");
    m_roamingCombo->addItems(QStringList() << qtTrId(DcpNetwork::RoamingAlwaysAllowText)
                                           << qtTrId(DcpNetwork::RoamingAlwaysAskText)
                                           << qtTrId(DcpNetwork::RoamingNeverAllowText));
    m_roamingIndexes.insert(AlwaysAllow, 0);
    m_roamingIndexes.insert(AlwaysAsk, 1);
    m_roamingIndexes.insert(NeverAllow, 2);
    gconfValueChanged(StorageKeys::RoamingPermission, m_storage->value(StorageKeys::RoamingPermission, AlwaysAsk));

    m_bgNormal = new SwitchItem(centralWidget());
    m_bgNormal->setHelpPageID(RESTRICTED_HELP_PAGE);
    m_bgNormal->setObjectName("bgConnectionNormal");

    m_bgRoaming = new SwitchItem(centralWidget());
    m_bgRoaming->setHelpPageID(RESTRICTED_HELP_PAGE);
    m_bgRoaming->setObjectName("bgConnectionRoaming");

    bool restrictedRoaming = m_storage->value(StorageKeys::RestrictedModeRoaming, true).toBool();
    BGRoamingStateChanged(restrictedRoaming);
    bool restrictedNormal = m_storage->value(StorageKeys::RestrictedMode, true).toBool();
    BGNormalStateChanged(restrictedNormal);

    m_countersItem = new DrillDownListItem(MBasicListItem::SingleTitle, centralWidget());

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, centralWidget());
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(m_roamingCombo);
    layout->addItem(m_bgNormal);
    layout->addItem(m_bgRoaming);
    layout->addItem(m_countersItem);

    m_bgNormal->showButtons();
    m_bgRoaming->showButtons();
    connect(m_bgNormal->button(), SIGNAL(toggled(bool)), this, SLOT(changeBGNormalState(bool)));
    connect(m_bgRoaming->button(), SIGNAL(toggled(bool)), this, SLOT(changeBGRoamingState(bool)));
    connect(m_countersItem, SIGNAL(clicked()), this, SIGNAL(countersButtonReleased()));
}

void NetworkDataContainer::gconfValueChanged(int key, QVariant value)
{
    TRACE << key << value;
    if (key == StorageKeys::RoamingPermission) {
        int state = value.toInt();
        disconnect(m_roamingCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(changeRoamingState(int)));
        m_roamingCombo->setCurrentIndex(m_roamingIndexes.value(state, defaultStateIndex()));
        connect(m_roamingCombo, SIGNAL(currentIndexChanged(int)), this, SLOT(changeRoamingState(int)));
    } else if (key == StorageKeys::RestrictedMode) {
        BGNormalStateChanged(value.toBool());
    } else if (key == StorageKeys::RestrictedModeRoaming) {
        BGRoamingStateChanged(value.toBool());
    }
}

void NetworkDataContainer::changeRoamingState(int index)
{
    TRACE;
    m_storage->blockSignals(true);
    m_storage->setValue(StorageKeys::RoamingPermission, m_roamingIndexes.key(index, AlwaysAsk));
    m_storage->blockSignals(false);
}

void NetworkDataContainer::changeBGNormalState(bool state)
{
    TRACE << state;
    m_storage->blockSignals(true);
    m_storage->setValue(StorageKeys::RestrictedMode, !state);
    m_storage->blockSignals(false);
    updateBGRoamingSwitch();
}

void NetworkDataContainer::changeBGRoamingState(bool state)
{
    TRACE << state;
    m_storage->blockSignals(true);
    m_storage->setValue(StorageKeys::RestrictedModeRoaming, !state);
    m_storage->blockSignals(false);
}

NetworkDataContainer::~NetworkDataContainer()
{
    TRACE;
}

void NetworkDataContainer::BGNormalStateChanged(bool restricted)
{
    TRACE << restricted;
    m_bgNormal->button()->blockSignals(true);
    m_bgNormal->button()->setChecked(!restricted);
    m_bgNormal->button()->blockSignals(false);
    updateBGRoamingSwitch();
}

void NetworkDataContainer::BGRoamingStateChanged(bool restricted)
{
    TRACE << restricted;
    if (m_bgRoaming->isEnabled()) {
        m_bgRoaming->button()->blockSignals(true);
        m_bgRoaming->button()->setChecked(!restricted);
        m_bgRoaming->button()->blockSignals(false);
    }
}

void NetworkDataContainer::retranslateUi()
{
    setTitle(qtTrId(DcpNetwork::DataText));
    m_roamingCombo->setTitle(qtTrId(DcpNetwork::RoamingTitleText));
    m_roamingCombo->setItemText(m_roamingIndexes.value(AlwaysAsk), qtTrId(DcpNetwork::RoamingAlwaysAskText));
    m_roamingCombo->setItemText(m_roamingIndexes.value(AlwaysAllow), qtTrId(DcpNetwork::RoamingAlwaysAllowText));
    m_roamingCombo->setItemText(m_roamingIndexes.value(NeverAllow), qtTrId(DcpNetwork::RoamingNeverAllowText));
    m_bgNormal->setTitle(qtTrId(DcpNetwork::RestrictedConnectionText));
    m_bgNormal->setSubtitle(qtTrId(DcpNetwork::AllowBgNormalText));
    m_bgRoaming->setTitle(qtTrId(DcpNetwork::RestrictedConnectionText));
    m_bgRoaming->setSubtitle(qtTrId(DcpNetwork::AllowBgRoamingText));
    m_countersItem->setTitle(qtTrId(DcpNetwork::DataCounterText));
}

int NetworkDataContainer::defaultStateIndex()
{
    return m_roamingIndexes.value(AlwaysAsk);
}

void NetworkDataContainer::updateBGRoamingSwitch()
{
    bool normal = m_bgNormal->button()->isChecked();
    m_bgRoaming->button()->blockSignals(true);
    if (normal) {
        QVariant restricted = m_storage->value(StorageKeys::RestrictedModeRoaming, true);
        m_bgRoaming->button()->setChecked(!restricted.toBool());
    } else {
        m_bgRoaming->button()->setChecked(normal);
    }
    m_bgRoaming->button()->blockSignals(false);
    m_bgRoaming->setEnabled(normal);
}
