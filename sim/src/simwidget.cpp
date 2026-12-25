#include "simwidget.h"

#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include "dcpsim.h"
#include "debug.h"
#include "headerwidget.h"
#include "simcontainer.h"
#include "simlogic.h"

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

SimWidget::SimWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    m_logic(0),
    m_header(0)
{
    TRACE;
    setReferer(0);
    MLayout *layout = createLayout(this);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    setLayout(layout);
    m_header = new HeaderWidget(this);
    m_header->setObjectName("SimSettings");
    policy->addItem(m_header);
    policy->addItem(createSeparator(this));
    SimContainer *container = new SimContainer(this);
    policy->addItem(container);
    m_logic = new SimLogic(container, this);
    connect(m_logic, SIGNAL(setSpinner(bool)), m_header, SLOT(setProgressIndicatorVisible(bool)));
    retranslateUi();
}

void SimWidget::retranslateUi()
{
    m_header->setText(qtTrId(DcpSim::SimCardText));
}
