#include "operatorcontainer.h"

#include <MLabel>
#include <QGraphicsLinearLayout>
#include "dcpnetwork.h"
#include "debug.h"
#include "haptics.h"
#include <MBanner>

static inline MLabel *createSpacer(QGraphicsItem *parent)
{
    MLabel *spacer = new MLabel(parent);
    spacer->setStyleName("CommonSpacer");
    return spacer;
}

static inline QGraphicsLinearLayout *createLayout(QGraphicsLayoutItem *parent)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, parent);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    return layout;
}

OperatorContainer::~OperatorContainer()
{
    TRACE;
    disconnect(this, 0, this, SLOT(selectOperatorFailed()));
    reset();
    m_operatorList->removeOperators();
}

void OperatorContainer::populateNetworkList(QList<OperatorEntry> operators, int selected)
{
    TRACE << operators.count() << selected;
    setSearching(false);
    MList::SelectionMode mode = MList::SingleSelection;
    if (operators.isEmpty()) {
        operators.append(OperatorEntry(qtTrId(DcpNetwork::NoAvailableNetworksText), "", "", "true"));
        mode = MList::NoSelection;
    }
    m_operatorList->setSelectionMode(mode);
    m_operatorList->insertOperators(selected, operators);
}

void OperatorContainer::availableOperatorsCanceled()
{
    TRACE;
    setSearching(false);
}

bool OperatorContainer::manualMode()
{
    bool manual = m_registration->mode() == NetworkRegistration::Manual;
    TRACE << manual;
    return manual;
}

void OperatorContainer::selectOperatorCanceled()
{
    TRACE;
}

void OperatorContainer::manualSelectionActivated()
{
    TRACE;
    m_operatorList->removeOperators();
    m_registration->scanOperators();
    setSearching(true);
}

void OperatorContainer::reset()
{
    TRACE;
    m_registration->reset();
}

void OperatorContainer::automaticSelectionActivated()
{
    TRACE;
    m_selected = -1;
    m_showCurrent = false;
    m_registration->selectOperator();
    setSearching(false);
}

void OperatorContainer::retranslateUi()
{
    TRACE;
    if (m_operatorList && m_operatorList->count() == 1 && m_operatorList->selectionMode() == MList::NoSelection)
        m_operatorList->updateEntry(0, OperatorEntry(qtTrId(DcpNetwork::NoAvailableNetworksText), "", "", ""));
}

void OperatorContainer::selectOperatorFailed()
{
    TRACE;
    MBanner *banner = new MBanner();
    banner->setTitle(qtTrId(DcpNetwork::NoAccessText));
    banner->setStyleName("InformationBanner");
    connect(banner, SIGNAL(clicked()), banner, SLOT(disappear()));
    banner->appear(MSceneWindow::DestroyWhenDone);
    Haptics::playEvent(this);
    emit selectionError(m_registration->rejectCode());
    m_operatorList->select(m_selected);
}

void OperatorContainer::availableOperatorsFailed()
{
    TRACE;
    populateNetworkList(QList<OperatorEntry>(), -1);
}

void OperatorContainer::selectOperatorSuccess()
{
    TRACE;
    m_selected = m_operatorList->selectedIndex();
    m_operatorList->setSpinner(false, m_operatorList->selectedIndex());
}

void OperatorContainer::setSearching(bool searching)
{
    TRACE << "old:" << m_searching << "vs." << searching;
    if (m_searching != searching) {
        m_searching = searching;
        emit searchingOperators(searching);
    }
}

void OperatorContainer::availableOperatorsSuccess()
{
    TRACE << m_registration->availableOperators().count();
    QList<OperatorEntry> entries;
    int selected = -1;
    int index = 0;
    foreach (AvailableOperator op, m_registration->availableOperators()) {
        QString icon = op.umts() ? QString("icon-m-common-3g") : QString("");
        entries.append(OperatorEntry(op.name(), icon, "", ""));
        TRACE << op.name() << op.mnc() << op.mcc() << op.umts() << op.availability();
        if (m_showCurrent && op.availability() == AvailableOperator::Current && selected == -1) {
            m_showCurrent = false;
            selected = index;
            TRACE << op.name() << "at" << index << "selected" << selected;
        }
        ++index;
    }
    m_selected = selected;
    populateNetworkList(entries, m_selected);
    retranslateUi();
}

void OperatorContainer::selectOperator(int index)
{
    TRACE << index << "in" << m_operatorList->count();
    m_registration->selectOperator(index);
    m_operatorList->setSpinner(true, index);
}

OperatorContainer::OperatorContainer(QGraphicsItem *parent) :
    MWidgetController(parent),
    m_registration(0),
    m_operatorList(0),
    m_showCurrent(false),
#ifdef NON_MATCHING
    m_searching(false),
#endif
    m_selected(-1)
{
    TRACE;
    m_registration = new NetworkRegistration(this);
    connect(m_registration, SIGNAL(selectionSuccess()), this, SLOT(selectOperatorSuccess()));
    connect(m_registration, SIGNAL(selectionFailure()), this, SLOT(selectOperatorFailed()));
    connect(m_registration, SIGNAL(selectionCanceled()), this, SLOT(selectOperatorCanceled()));
    connect(m_registration, SIGNAL(operatorsSuccess()), this, SLOT(availableOperatorsSuccess()));
    connect(m_registration, SIGNAL(operatorsFailure()), this, SLOT(availableOperatorsFailed()));
    connect(m_registration, SIGNAL(operatorsCanceled()), this, SLOT(availableOperatorsCanceled()));
    m_operatorList = new OperatorList(this);
    connect(m_operatorList, SIGNAL(operatorSelected(int)), this, SLOT(selectOperator(int)), Qt::QueuedConnection);

    QGraphicsLinearLayout *layout = createLayout(this);
    layout->addItem(m_operatorList);
    layout->addItem(createSpacer(this));
    retranslateUi();
    if (manualMode()) {
        m_showCurrent = true;
        manualSelectionActivated();
    }
}
