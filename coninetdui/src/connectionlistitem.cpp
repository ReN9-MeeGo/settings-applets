#include "connectionlistitem.h"
#include <MImageWidget>
#include <MLabel>
#include <MProgressIndicator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class ConnectionListItemPrivate
{
public:
    explicit ConnectionListItemPrivate(ConnectionListItem *);

    QGraphicsLayout *createLayout(const QString &cellName);

    ConnectionListItem *q_ptr;
    QGraphicsLinearLayout *layout;
    void *unused;
    MLabel *label;
    MImageWidget *typeImage;
    MImageWidget *securityImage;
    MImageWidget *drillDown;
    MProgressIndicator *spinner;
};

ConnectionListItem::ConnectionListItem(const QString &cellName, QGraphicsItem *parent)
    : MListItem(parent),
      d_ptr(new ConnectionListItemPrivate(this))
{
    ConnectionListItemPrivate *d = d_ptr;
    setStyleName("CommonPanelInverted");
    setLayout(d->createLayout(cellName));
}

QGraphicsLayout *ConnectionListItemPrivate::createLayout(const QString &cellName)
{
    if (layout) {
        delete layout;
        typeImage = 0;
        securityImage = 0;
        spinner = 0;
    }
    layout = new QGraphicsLinearLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    label = new MLabel;
    label->setStyleName("CommonSingleTitleInverted");
    label->setTextElide(true);
    layout->addItem(label);
    if (cellName == "TextCell") {
        return layout;
    }

    typeImage = new MImageWidget;
    typeImage->setStyleName("CommonMainIcon");
    typeImage->setVisible(false);
    layout->insertItem(0, typeImage);
    if (cellName.startsWith("ImageCell")) {
        if (cellName.contains("Security")) {
            securityImage = new MImageWidget;
            securityImage->setStyleName("CommonRightIcon");
            layout->addItem(securityImage);
            layout->setAlignment(securityImage, Qt::AlignVCenter);
        }
        if (cellName.contains("Progress")) {
            spinner = new MProgressIndicator(0, MProgressIndicator::spinnerType);
            spinner->setStyleName("CommonListItemSpinnerInverted");
            spinner->setUnknownDuration(true);
            layout->addItem(spinner);
            layout->setAlignment(spinner, Qt::AlignVCenter);
        } else if (cellName.endsWith("DrillDown")) {
            drillDown = new MImageWidget("icon-m-common-drilldown-arrow-inverse");
            drillDown->setStyleName("CommonDrillDownIcon");
            layout->addItem(drillDown);
            layout->setAlignment(drillDown, Qt::AlignVCenter);
        }
    }
    return layout;
}

void ConnectionListItem::setTypeImageName(const QString &name)
{
    ConnectionListItemPrivate *d = d_ptr;
    if (!d->typeImage) {
        return;
    }
    if (d->typeImage->image() == name) {
        return;
    }
    if (name.startsWith("/")) {
        QImage image(name);
        d->typeImage->setImage(image);
        d->typeImage->setVisible(true);
    } else {
        d->typeImage->setImage(name);
        d->typeImage->setVisible(true);
    }
}

void ConnectionListItem::setSecurityImageName(const QString &name)
{
    ConnectionListItemPrivate *d = d_ptr;
    if (!d->securityImage) {
        return;
    }
    if (d->securityImage->image() == name) {
        return;
    }
    d->securityImage->setImage(name);
}

ConnectionListItem::ConnectionListItem(QGraphicsItem *parent)
    : MListItem(parent),
      d_ptr(new ConnectionListItemPrivate(this))
{
}

ConnectionListItem::~ConnectionListItem()
{
    delete d_ptr;
}

void ConnectionListItem::setLabel(const QString &text)
{
    d_ptr->label->setText(text);
    setObjectName(text);
}

ConnectionListItemPrivate::ConnectionListItemPrivate(ConnectionListItem *q)
    : q_ptr(q),
      layout(0),
      unused(0),
      label(0),
      typeImage(0),
      securityImage(0),
      drillDown(0),
      spinner(0)
{
}

}
