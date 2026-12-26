#include "networkcellwidget.h"

#include <MButton>
#include "dcpnetwork.h"
#include "debug.h"

NetworkCellWidget::NetworkCellWidget(QGraphicsItem *parent) :
    SettingsItem(SettingsItem::SwitchWithTitle, parent)
{
    TRACE;
    m_cell = new NetworkCell(this);
    button()->setChecked(m_cell->nameDisplayEnabled());
    showButton();
    connect(button(), SIGNAL(toggled(bool)), this, SLOT(switchStateChanged(bool)));
    connect(m_cell, SIGNAL(cellNameDisplayEnabledChanged(bool)), this, SLOT(setSwitchState(bool)));
    retranslateUi();
}

NetworkCellWidget::~NetworkCellWidget()
{
    TRACE;
}

void NetworkCellWidget::switchStateChanged(bool state)
{
    TRACE << state;
    m_cell->setNameDisplayEnabled(state);
}

void NetworkCellWidget::setSwitchState(bool state)
{
    TRACE << state;
    if (state != button()->isChecked()) {
        button()->blockSignals(true);
        button()->setChecked(state);
        button()->blockSignals(false);
    }
    setSpinner(false);
}

void NetworkCellWidget::retranslateUi()
{
    setTitle(qtTrId(DcpNetwork::NetworkCellText));
}
