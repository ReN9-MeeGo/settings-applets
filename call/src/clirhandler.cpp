#include "clirhandler.h"

#include "dcpcall.h"
#include "debug.h"

void ClirHandler::clirSelected(int index)
{
    TRACE << index;
    setSearching();
    m_anonymity->setCallerIdSending(m_modes.key(ClirStatus(index)));
}

void ClirHandler::setSearching()
{
    TRACE << m_status;
    m_item->setSpinner(true);
    m_widget = m_item;
    emit clirChanged();
}

ClirHandler::ClirHandler(QObject *parent) :
    QObject(parent),
    m_combo(0),
    m_item(0),
    m_widget(0),
    m_anonymity(0),
    m_status(Unknown)
{
    TRACE;
    m_modes[Anonymity::Error] = Unknown;
    m_modes[Anonymity::NetworkDefault] = NetworkDefault;
    m_modes[Anonymity::ShowCallerId] = SendCallerId;
    m_modes[Anonymity::HideCallerId] = HideCallerId;

    m_item = new SettingsItem(SettingsItem::TitleWithSubtitle);
    m_item->setStyleName("CommonPanelNoFeedbackInverted");
    m_item->setObjectName("ClirItem");
    m_item->setSpinner(true);
    m_widget = m_item;
    retranslateUi();
}

void ClirHandler::retranslateUi()
{
    TRACE;
    if (m_combo) {
        m_combo->setTitle(qtTrId(DcpCall::SendCallerId));
        m_combo->setItemText(NetworkDefault, qtTrId(DcpCall::LetNetworkChoose));
        m_combo->setItemText(SendCallerId, qtTrId(DcpCall::YesText));
        m_combo->setItemText(HideCallerId, qtTrId(DcpCall::NoText));
    }
    m_item->setTitle(qtTrId(DcpCall::SendCallerId));
    m_item->setSubtitle("");
}

void ClirHandler::dismissClirWidget()
{
    TRACE;
    if (m_combo)
        m_combo->dismiss();
}

void ClirHandler::initClirWidget(CellularIfConstants::ClirStatus status, CellularIfConstants::SSError error)
{
    TRACE << status << error;
    if (status != 1 && status != 2) {
        TRACE << "to default";
        m_status = NetworkDefault;
    }
    if (!m_anonymity) {
        m_anonymity = new Anonymity(this);
        connect(m_anonymity, SIGNAL(callerIdSendingResult(Anonymity::AnonymityMode)),
                this, SLOT(clirResult(Anonymity::AnonymityMode)));
    }
    m_anonymity->requestCallerIdSending();
}

void ClirHandler::clirResult(Anonymity::AnonymityMode result)
{
    TRACE << result;
    m_status = m_modes.value(result, Unknown);
    updateWidget();
}

void ClirHandler::updateWidget()
{
    TRACE << m_status;
    if (!m_combo) {
        m_combo = new MComboBox();
        m_combo->setStyleName("CommonComboBoxInverted");
        m_combo->setObjectName("ClirCombo");
        m_combo->setIconVisible(false);
        m_combo->setTitle(qtTrId(DcpCall::SendCallerId));
        m_combo->insertItem(NetworkDefault, qtTrId(DcpCall::LetNetworkChoose));
        m_combo->insertItem(SendCallerId, qtTrId(DcpCall::YesText));
        m_combo->insertItem(HideCallerId, qtTrId(DcpCall::NoText));
    }
    if (m_combo->currentIndex() != m_status) {
        disconnect(m_combo, SIGNAL(currentIndexChanged(int)), this, SLOT(clirSelected(int)));
        m_combo->setCurrentIndex(m_status);
        connect(m_combo, SIGNAL(currentIndexChanged(int)), this, SLOT(clirSelected(int)), Qt::UniqueConnection);
    }
    m_item->setSpinner(false);
    m_widget = m_combo;
    retranslateUi();
    emit clirChanged();
}

ClirHandler::~ClirHandler()
{
    delete m_combo;
    delete m_item;
}
