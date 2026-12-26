#ifndef COMMONWIDGETS_H
#define COMMONWIDGETS_H

#include <MLabel>
#include <MSeparator>

static inline MLabel *createHeader(QGraphicsItem *parent, const QString &name)
{
    MLabel *label = new MLabel(parent);
    label->setStyleName("CommonHeaderInverted");
    label->setObjectName(name);
    label->setSizePolicy(label->sizePolicy().horizontalPolicy(), QSizePolicy::Fixed);
    return label;
}

static inline MSeparator *createHeaderDivider(QGraphicsItem *parent)
{
    MSeparator *separator = new MSeparator(parent);
    separator->setStyleName("CommonHeaderDividerInverted");
    return separator;
}

static inline MSeparator *createItemDivider(QGraphicsItem *parent)
{
    MSeparator *separator = new MSeparator(parent);
    separator->setStyleName("CommonItemDividerInverted");
    return separator;
}

#endif
