#include "drilldownitem.h"
#include <MImageWidget>
#include <MLabel>
#include <QGraphicsGridLayout>

DrillDownItem::DrillDownItem(QGraphicsItem *parent) :
    MBasicListItem(MBasicListItem::TitleWithSubtitle, parent)
{
    setStyleName("CommonPanelInverted");
}

QGraphicsLayout *DrillDownItem::createLayout()
{
    QGraphicsGridLayout *layout = new QGraphicsGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    titleLabelWidget()->setStyleName("CommonTitleInverted");
    layout->addItem(titleLabelWidget(), 0, 0);

    subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
    layout->addItem(subtitleLabelWidget(), 1, 0);

    QGraphicsWidget *spacer = new QGraphicsWidget;
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addItem(spacer, 2, 0);

    imageWidget()->setStyleName("CommonDrillDownIcon");
    imageWidget()->setImage("icon-m-common-drilldown-arrow-inverse");
    layout->addItem(imageWidget(), 0, 1, 3, 1);
    layout->setAlignment(imageWidget(), Qt::AlignCenter);
    return layout;
}

DrillDownItem::~DrillDownItem()
{
}
