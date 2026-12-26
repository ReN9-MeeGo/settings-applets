#include "drilldownitem.h"
#include <MImageWidget>
#include <MLabel>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class DrillDownItemPrivate
{
public:
    DrillDownItemPrivate(DrillDownItem *q);

    DrillDownItem *q_ptr;
    QGraphicsLinearLayout *layout;    // 0x4
    QGraphicsLinearLayout *textLayout;    // 0x8
    MImageWidget *imageWidget;    // 0xc
    MLabel *titleLabel;    // 0x10
    MLabel *subtitleLabel;    // 0x14
};

DrillDownItem::DrillDownItem(QGraphicsItem *parent)
    : MListItem(parent),
      d_ptr(new DrillDownItemPrivate(this))
{
    setStyleName("CommonPanel");
}

DrillDownItem::~DrillDownItem()
{
}

void DrillDownItem::setImageWidget(MImageWidget *imageWidget)
{
    DrillDownItemPrivate *d = d_ptr;
    delete d->imageWidget;
    d->imageWidget = imageWidget;
    imageWidget->setStyleName("CommonMainIcon");
    d->layout->insertItem(0, imageWidget);
}

void DrillDownItem::setSubtitle(const QString &title)
{
    DrillDownItemPrivate *d = d_ptr;
    if (d->subtitleLabel) {
        d->subtitleLabel->setText(title);
    } else {
        d->titleLabel->setStyleName("CommonTitle");
        d->subtitleLabel = new MLabel(title);
        d->subtitleLabel->setStyleName("CommonSubTitle");
        d->textLayout->addItem(d->subtitleLabel);
        d->textLayout->addStretch();
    }
}

void DrillDownItem::setTitle(const QString &title)
{
    d_ptr->titleLabel->setText(title);
}

QString DrillDownItem::title() const
{
    return d_ptr->titleLabel->text();
}

MImageWidget *DrillDownItem::imageWidget() const
{
    return d_ptr->imageWidget;
}

DrillDownItemPrivate::DrillDownItemPrivate(DrillDownItem *q)
    : q_ptr(q),
      imageWidget(0),
      subtitleLabel(0)
{
    layout = new QGraphicsLinearLayout(Qt::Horizontal);
    textLayout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->setSpacing(0);
    titleLabel = new MLabel;
    titleLabel->setStyleName("CommonSingleTitle");
    textLayout->addItem(titleLabel);
    layout->addItem(textLayout);
    layout->addStretch();
    MImageWidget *icon = new MImageWidget("icon-m-common-drilldown-arrow-inverse");
    icon->setStyleName("CommonDrilldownIcon");
    layout->addItem(icon);
    layout->setAlignment(icon, Qt::AlignVCenter);
    q->setLayout(layout);
}

}
