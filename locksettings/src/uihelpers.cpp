#include "uihelpers.h"
#include <MContainer>
#include <MHelpButton>
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>

MSeparator *createSeparator(QGraphicsWidget *, const QString &styleName)
{
    MSeparator *separator = new MSeparator();
    if (separator)
        separator->setStyleName(styleName);
    return separator;
}

MLabel *createHeader(QGraphicsWidget *parent, QGraphicsLinearLayout *layout, const QString &containerStyle,
                     const QString &labelStyle, MHelpButton *helpButton)
{
    MContainer *container = createContainer(parent, containerStyle, false);

    MLabel *label = new MLabel();
    label->setStyleName(labelStyle);
    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QGraphicsLinearLayout *headerLayout = new QGraphicsLinearLayout(Qt::Horizontal);
    headerLayout->setSpacing(0);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->addItem(label);
    headerLayout->setAlignment(label, Qt::AlignLeft | Qt::AlignVCenter);
    if (helpButton) {
        headerLayout->addItem(helpButton);
        headerLayout->setAlignment(helpButton, Qt::AlignRight | Qt::AlignVCenter);
    }
    container->centralWidget()->setLayout(headerLayout);
    layout->addItem(container);
    return label;
}

MContainer *createContainer(QGraphicsWidget *, const QString &styleName, bool headerVisible)
{
    MContainer *container = new MContainer();
    container->setContentsMargins(0, 0, 0, 0);
    container->setStyleName(styleName);
    container->setHeaderVisible(headerVisible);
    return container;
}
