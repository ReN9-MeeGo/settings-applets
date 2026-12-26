#include "selectionwidget.h"

#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include "dcpnetwork.h"
#include "debug.h"
#include "headerwidget.h"
#include "operatorcontainer.h"
#include "selectionmodewidget.h"

static inline MLabel *createSpacer(QGraphicsItem *parent)
{
    MLabel *spacer = new MLabel(parent);
    spacer->setStyleName("CommonSpacer");
    return spacer;
}

static inline MLayout *createLayout(QGraphicsLayoutItem *parent)
{
    MLayout *layout = new MLayout(parent);
    layout->setContentsMargins(0, 0, 0, 0);
    return layout;
}

void SelectionWidget::automaticSelected()
{
    TRACE;
    showOperatorContainer(false);
    m_operatorContainer->automaticSelectionActivated();
}

SelectionWidget::~SelectionWidget()
{
    TRACE;
    showOperatorContainer(true);
}

SelectionWidget::SelectionWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_policy(0),
    m_modeWidget(0),
    m_operatorContainer(0),
    m_header(0)
{
    TRACE;
    initWidget();
}

void SelectionWidget::initWidget()
{
    TRACE;
    m_header = new HeaderWidget(this);
    m_modeWidget = new SelectionModeWidget(this);
    m_operatorContainer = new OperatorContainer(this);
    m_policy = new MLinearLayoutPolicy(createLayout(this), Qt::Vertical);
    m_policy->addItem(m_header);
    m_policy->addItem(createSpacer(this));
    m_policy->addItem(m_modeWidget);
    m_policy->addItem(createSpacer(this));
    if (m_modeWidget->manualMode()) {
        showOperatorContainer(true);
        setSpinner(true);
    }
    connect(m_modeWidget, SIGNAL(manualSelected()), this, SLOT(manualSelected()));
    connect(m_modeWidget, SIGNAL(automaticSelected()), this, SLOT(automaticSelected()));
    connect(m_operatorContainer, SIGNAL(searchingOperators(bool)), this, SLOT(setSpinner(bool)));
    connect(m_operatorContainer, SIGNAL(searchingOperators(bool)), m_modeWidget, SLOT(disableManualSelection(bool)));
    retranslateUi();
}

void SelectionWidget::showOperatorContainer(bool show)
{
    TRACE << show;
    if (show) {
        if (m_policy->indexOf(m_operatorContainer) == -1)
            m_policy->addItem(m_operatorContainer);
    } else {
        setSpinner(show);
        m_policy->removeItem(m_operatorContainer);
    }
    m_operatorContainer->setVisible(show);
}

void SelectionWidget::setSpinner(bool start)
{
    TRACE << start;
    m_header->setProgressIndicatorVisible(start);
}

bool SelectionWidget::back()
{
    TRACE;
    if (m_modeWidget->manualMode())
        m_operatorContainer->reset();
    return DcpWidget::back();
}

void SelectionWidget::manualSelected()
{
    TRACE;
    showOperatorContainer(true);
    m_operatorContainer->manualSelectionActivated();
}

void SelectionWidget::retranslateUi()
{
    m_header->setText(qtTrId(DcpNetwork::NetworkSelectionText));
}
