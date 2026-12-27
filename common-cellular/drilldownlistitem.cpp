#include "drilldownlistitem.h"

#include <MImageWidget>
#include <MLabel>
#include <MWidgetCreator>
#include <QGraphicsGridLayout>

M_REGISTER_WIDGET_NO_CREATE(DrillDownListItem)

QGraphicsLayout *DrillDownListItem::createLayout()
{
    if (itemStyle() == IconWithTitleAndSubtitle || itemStyle() == IconWithTitle)
        return MBasicListItem::createLayout();

    QGraphicsGridLayout *layout = new QGraphicsGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

#ifdef NON_MATCHING
    // The other style has no size, so the arrow would not follow the ppi.
    imageWidget()->setStyleName("CommonDrillDownIcon");
#else
    imageWidget()->setStyleName("CommonDrilldownIconInverted");
#endif
    imageWidget()->setImage("icon-m-common-drilldown-arrow-inverse");

    if (itemStyle() == SingleTitle) {
        titleLabelWidget()->setStyleName("CommonSingleTitleInverted");
        layout->addItem(titleLabelWidget(), 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
        layout->addItem(imageWidget(), 0, 1, Qt::AlignHCenter | Qt::AlignVCenter);
    } else if (itemStyle() == TitleWithSubtitle) {
        titleLabelWidget()->setStyleName("CommonTitleInverted");
        subtitleLabelWidget()->setStyleName("CommonSubTitleInverted");
        subtitleLabelWidget()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        layout->addItem(titleLabelWidget(), 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
        layout->addItem(subtitleLabelWidget(), 1, 0, Qt::AlignLeft | Qt::AlignVCenter);
        layout->addItem(createSpacer(), 2, 0, 1, 1);
        layout->addItem(imageWidget(), 0, 1, 3, 1, Qt::AlignHCenter | Qt::AlignVCenter);
    }
    titleLabelWidget()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    layout->setColumnStretchFactor(0, 1);
    return layout;
}

DrillDownListItem::DrillDownListItem(MBasicListItem::ItemStyle style, QGraphicsItem *parent) :
    MBasicListItem(style, parent)
{
    setStyleName("CommonPanelInverted");
}

DrillDownListItem::~DrillDownListItem()
{
}

QGraphicsWidget *DrillDownListItem::createSpacer()
{
    QGraphicsWidget *spacer = new QGraphicsWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    return spacer;
}

void DrillDownListItem::setImageWidget(MImageWidget *imageWidget)
{
    MBasicListItem::setImageWidget(imageWidget);
}

MImageWidget *DrillDownListItem::imageWidget()
{
    return MBasicListItem::imageWidget();
}
