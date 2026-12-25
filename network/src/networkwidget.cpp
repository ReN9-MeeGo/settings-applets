#include "networkwidget.h"

#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <QDBusConnection>
#include <QDBusInterface>
#include "dcpnetwork.h"
#include "debug.h"
#include "drilldownlistitem.h"
#include "headerwidget.h"
#include "infowidget.h"
#include "networkapplet.h"
#include "networkchecker.h"
#include "networkcontainer.h"
#include "networkdatacontainer.h"

#define PIN_SERVICE "com.nokia.cellui.pin"
#define PIN_PATH "/com/nokia/cellui/pin"
#define PIN_INTERFACE "com.nokia.cellui.pin.PinCodeQuery"

static inline MSeparator *createSeparator(QGraphicsItem *parent)
{
    MSeparator *separator = new MSeparator(parent, Qt::Horizontal);
    separator->setStyleName("CommonHeaderDividerInverted");
    return separator;
}

static inline MLayout *createLayout(QGraphicsLayoutItem *parent)
{
    MLayout *layout = new MLayout(parent);
    layout->setContentsMargins(0, 0, 0, 0);
    return layout;
}

NetworkWidget::NetworkWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_networkChecker(0),
    m_simChecker(0),
    m_policy(0),
    m_networkContainer(0),
    m_dataContainer(0),
    m_header(0),
    m_simStatus(SimChecker::Status(-1)),
    m_pinQuery(0),
    m_infoWidget(0),
    m_simItem(0),
    m_divider(0)
{
    TRACE;
    setObjectName("NetworkWidget");
    initWidget();
}

NetworkWidget::~NetworkWidget()
{
    TRACE;
    delete m_networkContainer;
}

void NetworkWidget::initWidget()
{
    TRACE;
    m_header = new HeaderWidget(this);
    m_header->setObjectName("NetworkHeader");
    m_policy = new MLinearLayoutPolicy(createLayout(this), Qt::Vertical);
    m_policy->addItem(m_header);
    m_policy->addStretch(1);
    retranslateUi();
    setSpinner(true);
    m_networkChecker = new NetworkChecker(this);
    connect(m_networkChecker, SIGNAL(networkStatus(bool)), this, SLOT(networkStateChanged(bool)));
    m_simChecker = new SimChecker(this);
    connect(m_simChecker, SIGNAL(statusChange(SimChecker::Status)), this, SLOT(updateContainers(SimChecker::Status)));
    connect(m_simChecker, SIGNAL(callingChanged(bool)), this, SIGNAL(disableChanges(bool)));
    connect(m_simChecker, SIGNAL(callingChanged(bool)), this, SLOT(callingChanged(bool)));
}

void NetworkWidget::updateContainers(SimChecker::Status status)
{
    TRACE << "New status:" << status << "old:" << m_simStatus;
    setSpinner(false);
    initDataContainer();
    if (status == m_simStatus)
        return;
    m_simStatus = status;
    if (status == SimChecker::Ready) {
        showSimItem(false);
        showInfoWidget(false);
        showDivider(false);
        showNetworkContainer(true);
    } else {
        bool simItem = status == SimChecker::CodeRequired || status == SimChecker::SimLocked;
        showNetworkContainer(false);
        showDivider(true);
        showSimItem(simItem);
        showInfoWidget(!simItem);
        changeWidget(NetworkApplet::NetworkPage);
    }
    retranslateUi();
    emit updateDone();
}

void NetworkWidget::setSpinner(bool show)
{
    TRACE << show;
    m_header->setProgressIndicatorVisible(show);
}

void NetworkWidget::showNetworkContainer(bool show)
{
    TRACE << show << "sim:" << m_simStatus << "count:" << m_policy->count();
    if (show) {
        if (!m_networkContainer) {
            m_networkContainer = new NetworkContainer(this);
            m_networkContainer->setObjectName("GeneralContainer");
            connect(m_networkContainer, SIGNAL(selectionButtonReleased()), this, SLOT(selectionButtonReleased()));
            connect(this, SIGNAL(disableChanges(bool)), m_networkContainer, SIGNAL(disableChanges(bool)));
            emit disableChanges(m_simChecker->isCalling());
        }
        if (m_policy->indexOf(m_networkContainer) == -1)
            m_policy->insertItem(1, m_networkContainer);
        m_networkContainer->refresh();
        m_networkContainer->setVisible(show);
    } else if (m_networkContainer) {
        m_policy->removeItem(m_networkContainer);
        m_networkContainer->setVisible(show);
    } else {
        TRACE << "nothing to hide";
    }
}

void NetworkWidget::networkStateChanged(bool networkOn)
{
    TRACE << "****" << networkOn;
    if (m_networkContainer)
        m_networkContainer->refresh();
}

void NetworkWidget::showSimItem(bool show)
{
    TRACE << show << int(m_simItem);
    if (!show && !m_simItem)
        return;
    if (!show) {
        m_policy->removeItem(m_simItem);
        if (m_simItem)
            m_simItem->setVisible(false);
        return;
    }
    if (!m_simItem) {
        m_simItem = new DrillDownListItem(MBasicListItem::SingleTitle, this);
        m_simItem->setObjectName("PhoneSimItem");
        connect(m_simItem, SIGNAL(clicked()), this, SLOT(activateSimPressed()));
    }
    if (m_policy->indexOf(m_simItem) == -1)
        m_policy->insertItem(2, m_simItem);
    m_simItem->setVisible(true);
}

void NetworkWidget::selectionButtonReleased()
{
    TRACE << "calling:" << m_simChecker->isCalling();
    if (!m_simChecker->isCalling())
        changeWidget(NetworkApplet::SelectionPage);
}

void NetworkWidget::dataCounterButtonReleased()
{
    TRACE;
    changeWidget(NetworkApplet::CountersPage);
}

void NetworkWidget::activateSimPressed()
{
    TRACE;
    if (!m_pinQuery) {
        m_pinQuery = new QDBusInterface(PIN_SERVICE, PIN_PATH, PIN_INTERFACE, QDBusConnection::systemBus(), this);
        connect(m_pinQuery, SIGNAL(PinQueryDone(bool)), this, SLOT(pinQueryDone(bool)));
    }
    if (m_pinQuery->isValid())
        m_pinQuery->call(QString("LaunchPinQuery"), QString("PIN"));
    else
        qWarning() << Q_FUNC_INFO << "No interface to PIN query!";
}

void NetworkWidget::showInfoWidget(bool show)
{
    TRACE << show << int(m_infoWidget);
    if (!show && !m_infoWidget)
        return;
    if (!show) {
        m_policy->removeItem(m_infoWidget);
        if (m_infoWidget)
            m_infoWidget->setVisible(false);
        return;
    }
    if (!m_infoWidget) {
        m_infoWidget = new InfoWidget(this);
        m_infoWidget->setObjectName("PhoneInfoWidget");
    }
    if (m_policy->indexOf(m_infoWidget) == -1)
        m_policy->insertItem(2, m_infoWidget);
    m_infoWidget->setVisible(true);
}

void NetworkWidget::showDivider(bool show)
{
    TRACE << show << int(m_divider);
    if (!show && !m_divider)
        return;
    if (!show) {
        delete m_divider;
        m_divider = 0;
        return;
    }
    if (!m_divider) {
        m_divider = createSeparator(this);
        m_divider->setObjectName("TitleDivider");
    }
    if (m_policy->indexOf(m_divider) == -1)
        m_policy->insertItem(1, m_divider);
    m_divider->setVisible(true);
}

void NetworkWidget::pinQueryDone(bool ok)
{
    TRACE << ok;
}

bool NetworkWidget::back()
{
    TRACE;
    return DcpWidget::back();
}

void NetworkWidget::initDataContainer()
{
    if (m_dataContainer)
        return;
    TRACE;
    m_dataContainer = new NetworkDataContainer(this);
    m_dataContainer->setObjectName("DataContainer");
    connect(m_dataContainer, SIGNAL(countersButtonReleased()), this, SLOT(dataCounterButtonReleased()));
    m_policy->insertItem(1, m_dataContainer);
}

void NetworkWidget::retranslateUi()
{
    m_header->setText(qtTrId(DcpNetwork::PhoneNetworkText));
    if (m_simItem)
        m_simItem->setTitle(qtTrId(DcpNetwork::ActivateSimText));
    if (m_infoWidget)
        m_infoWidget->setText(infoText());
}

QString NetworkWidget::infoText()
{
    QString text("");
    switch (m_simStatus) {
    case SimChecker::Rejected:
    case SimChecker::NotReady:
        text = qtTrId(DcpNetwork::SimErrorText);
        break;
    case SimChecker::NoSim:
        text = qtTrId(DcpNetwork::NoSimInfo);
        break;
    case SimChecker::Offline:
        text = qtTrId(DcpNetwork::FlightModeText);
        break;
    default:
        break;
    }
    return text;
}

void NetworkWidget::callingChanged(bool calling)
{
    if (calling)
        changeWidget(NetworkApplet::NetworkPage);
}
