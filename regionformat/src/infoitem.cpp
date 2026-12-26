#include "infoitem.h"
#include <MLabel>
#include <QGraphicsLinearLayout>

InfoItem::InfoItem(const QString &name, QGraphicsWidget *parent) :
    MStylableWidget(parent)
{
    setObjectName(name);
    setStyleName("CommonPanelInverted");

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);

    titleLabel = new MLabel;
    titleLabel->setObjectName(objectName() + "Title");
    titleLabel->setContentsMargins(0, 0, 0, 0);
    titleLabel->setStyleName("CommonTitleInverted");
    layout->addItem(titleLabel);

    contentLabel = new MLabel;
    contentLabel->setObjectName(objectName() + "Content");
    contentLabel->setContentsMargins(0, 0, 0, 0);
    contentLabel->setStyleName("CommonSubTitleInverted");
    layout->addItem(contentLabel);

    QGraphicsWidget *spacer = new QGraphicsWidget;
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addItem(spacer);

    setLayout(layout);
}

InfoItem::~InfoItem()
{
}

void InfoItem::setTitle(const QString &title)
{
    titleLabel->setText(title);
}

void InfoItem::setContent(const QString &content)
{
    contentLabel->setText(content);
}
