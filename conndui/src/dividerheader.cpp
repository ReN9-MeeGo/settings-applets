#include "dividerheader.h"
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class DividerHeaderPrivate
{
public:
    DividerHeaderPrivate();

    MLabel *label;
    QGraphicsLinearLayout *layout;    // 0x4
};

DividerHeaderPrivate::DividerHeaderPrivate()
    : label(0),
      layout(0)
{
}

DividerHeader::DividerHeader(QString title, QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new DividerHeaderPrivate)
{
    DividerHeaderPrivate *d = d_ptr;
    d->layout = new QGraphicsLinearLayout(Qt::Horizontal);
    d->layout->setContentsMargins(0, 0, 0, 0);
    d->layout->setSpacing(0);
    setLayout(d->layout);

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonGroupHeaderDivider");
    separator->setSizePolicy(QSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed));
    d->layout->addItem(separator);

    d->label = new MLabel(title);
    d->label->setStyleName("CommonGroupHeader");
    d->label->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed));
    d->layout->addItem(d->label);
    setStyleName("CommonGroupHeaderPanel");
}

void DividerHeader::setLabel(MLabel *label)
{
    DividerHeaderPrivate *d = d_ptr;
    delete d->label;
    d->label = label;
    d->layout->addItem(label);
}

MLabel *DividerHeader::label()
{
    return d_ptr->label;
}

}
