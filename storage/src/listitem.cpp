#include "listitem.h"
#include <MImageWidget>
#include <MLabel>
#include <QGraphicsLinearLayout>
#include <QPixmap>

class ListItem::Private     // sizeof 0xc
{
public:
    MLabel *title;          // 0x0
    MLabel *subtitle;       // 0x4
    MImageWidget *image;    // 0x8
};

ListItem::ListItem(const QString &title, const QString &subtitle, QGraphicsItem *parent) :
    MListItem(parent),
    d(0)
{
    d = new Private;

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal);
    QGraphicsLinearLayout *textLayout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    textLayout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    textLayout->setSpacing(0);

    d->image = new MImageWidget;
    d->image->setStyleName("CommonMainIcon");
    layout->addItem(d->image);
    layout->addItem(textLayout);
    layout->setStretchFactor(d->image, 0);
    layout->setStretchFactor(textLayout, 1);

    d->title = new MLabel(title);
    d->title->setStyleName("CommonTitleInverted");
    d->subtitle = new MLabel(subtitle);
    d->subtitle->setStyleName("CommonSubTitleInverted");
    textLayout->addItem(d->title);
    textLayout->addItem(d->subtitle);

    setLayout(layout);
    setAcceptedMouseButtons(0);
}

ListItem::~ListItem()
{
    if (d) {
        delete d;
        d = 0;
    }
}

void ListItem::setTitle(const QString &title)
{
    d->title->setText(title);
}

void ListItem::setSubtitle(const QString &subtitle)
{
    d->subtitle->setText(subtitle);
}

void ListItem::setImage(const QString &image)
{
    QPixmap pixmap(image);
    if (pixmap.isNull()) {
        d->image->setImage(image);
    } else {
        d->image->setPixmap(pixmap);
    }
}
