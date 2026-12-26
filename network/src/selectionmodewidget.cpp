#include "selectionmodewidget.h"

#include <MButton>
#include <MButtonGroup>
#include <QGraphicsLinearLayout>
#include "dcpnetwork.h"
#include "debug.h"

static inline QGraphicsLinearLayout *createLayout(QGraphicsLayoutItem *parent)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal, parent);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    return layout;
}

void SelectionModeWidget::retranslateUi()
{
    m_automaticButton->setText(qtTrId(DcpNetwork::AutomaticText));
    m_manualButton->setText(qtTrId(DcpNetwork::ManualText));
}

bool SelectionModeWidget::manualMode()
{
    return m_registration->mode() == NetworkRegistration::Manual;
}

SelectionModeWidget::SelectionModeWidget(QGraphicsItem *parent) :
    MWidgetController(parent),
    m_registration(0),
    m_automaticButton(0),
    m_manualButton(0),
    m_manualDisabled(false)
{
    TRACE;
    setObjectName("NetworkSelectionWidget");

    m_automaticButton = new MButton(this);
    m_automaticButton->setStyleName("CommonLeftSplitButtonInverted");
    m_automaticButton->setObjectName("AutomaticButton");
    m_automaticButton->setCheckable(true);

    m_manualButton = new MButton(this);
    m_manualButton->setStyleName("CommonRightSplitButtonInverted");
    m_manualButton->setObjectName("ManualButton");
    m_manualButton->setCheckable(true);

    MButtonGroup *group = new MButtonGroup(this);
    group->addButton(m_automaticButton);
    group->addButton(m_manualButton);
    group->setExclusive(true);
    connect(group, SIGNAL(buttonClicked(MButton*)), this, SLOT(doButtonSelected(MButton*)));

    QGraphicsLinearLayout *layout = createLayout(this);
    layout->addStretch();
    layout->addItem(m_automaticButton);
    layout->addItem(m_manualButton);
    layout->addStretch();

    m_registration = new NetworkRegistration(this);
    connect(m_registration, SIGNAL(modeChanged(int)), this, SLOT(doModeChanged(int)));
    refresh();
    retranslateUi();
}

SelectionModeWidget::~SelectionModeWidget()
{
    TRACE;
}

void SelectionModeWidget::refresh()
{
    TRACE << m_registration->mode();
    doModeChanged(m_registration->mode());
}

bool SelectionModeWidget::forcedMode()
{
    return forcedMode(m_registration->mode());
}

void SelectionModeWidget::doButtonSelected(MButton *button)
{
    TRACE << button->objectName();
    if (button == m_manualButton && !forcedMode()) {
        if (!m_manualDisabled)
            emit manualSelected();
    } else {
        emit automaticSelected();
    }
}

void SelectionModeWidget::doModeChanged(int mode)
{
    TRACE << mode;
    if (mode == NetworkRegistration::Manual)
        m_manualButton->setChecked(true);
    else
        m_automaticButton->setChecked(true);
    bool forced = forcedMode(mode);
    m_manualButton->setCheckable(!forced);
    if (forced)
        emit automaticSelected();
}

void SelectionModeWidget::disableManualSelection(bool disable)
{
    TRACE << disable;
    m_manualDisabled = disable;
}

bool SelectionModeWidget::forcedMode(int mode)
{
    return mode == NetworkRegistration::UnknownMode || mode == NetworkRegistration::ForcedAutomatic;
}
