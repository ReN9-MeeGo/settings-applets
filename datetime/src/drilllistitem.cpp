#include "drilllistitem.h"
#include <MImageWidget>
#include <MLabel>
#include <QGraphicsGridLayout>

DrillListItem::DrillListItem(QGraphicsWidget *parent) :
    MBasicListItem(MBasicListItem::TitleWithSubtitle, parent)
{
    setStyleName("CommonPanelInverted");
}

DrillListItem::~DrillListItem()
{
}

QGraphicsLayout *DrillListItem::createLayout()
{
    QGraphicsGridLayout *layout = new QGraphicsGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    titleLabelWidget()->setStyleName("CommonTitleInverted");
    titleLabelWidget()->setAlignment(Qt::AlignTop);
    layout->addItem(titleLabelWidget(), 0, 0);
    layout->setAlignment(titleLabelWidget(), Qt::AlignLeft | Qt::AlignTop);

    subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
    layout->addItem(subtitleLabelWidget(), 1, 0);

    QGraphicsWidget *spacer = new QGraphicsWidget;
    spacer->setContentsMargins(0, 0, 0, 0);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addItem(spacer, 2, 0, 1, 1);

    arrow = new MImageWidget("icon-m-common-drilldown-arrow-inverse");
    arrow->setStyleName("CommonDrillDownIcon");
    layout->addItem(arrow, 0, 1, 3, 1, Qt::AlignRight | Qt::AlignVCenter);
    return layout;
}

void DrillListItem::setDisabled(bool disabled)
{
    setEnabled(!disabled);
    if (disabled) {
        arrow->setOpacity(0.3);
    } else {
        arrow->setOpacity(1);
    }
}
