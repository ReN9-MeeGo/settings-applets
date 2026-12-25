#include "headerwidget.h"

#include <MLabel>
#include <MProgressIndicator>
#include <QGraphicsLinearLayout>
#include "debug.h"

static inline MLabel *createLabel(QGraphicsItem *parent, const QString &name)
{
    MLabel *label = new MLabel(parent);
    label->setStyleName("CommonHeaderInverted");
    label->setObjectName(name);
    label->setSizePolicy(label->sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    return label;
}

void HeaderWidget::setProgressIndicatorVisible(bool enable)
{
    TRACE << enable;
    m_spinner->setVisible(enable);
    m_spinner->setUnknownDuration(enable);
}

HeaderWidget::HeaderWidget(QGraphicsItem *parent) :
    QGraphicsWidget(parent)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal, this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    m_label = createLabel(this, "headerLabel");
    m_spinner = new MProgressIndicator(this, MProgressIndicator::spinnerType);
    m_spinner->setStyleName("CommonListItemSpinnerInverted");
    m_spinner->setUnknownDuration(false);
    m_spinner->setVisible(false);
    layout->addItem(m_label);
    layout->setAlignment(m_label, Qt::AlignLeft);
    layout->addItem(m_spinner);
    layout->setAlignment(m_spinner, Qt::AlignRight | Qt::AlignVCenter);
}

void HeaderWidget::setText(const QString &text)
{
    m_label->setText(text);
}
