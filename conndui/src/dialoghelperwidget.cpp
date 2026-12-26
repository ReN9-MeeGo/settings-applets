#include "dialoghelperwidget.h"
#include <MWidgetController>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class DialogHelperWidgetPrivate
{
public:
    DialogHelperWidgetPrivate() : centralWidget(0) {}

    bool hasInvertedStyle(const QString &styleName);
    void invert(QGraphicsItem *item);

    MWidget *centralWidget;
};

DialogHelperWidget::DialogHelperWidget(MWidget *centralWidget, QGraphicsItem *parent)
    : MWidget(parent),
      d_ptr(new DialogHelperWidgetPrivate)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    setLayout(layout);
    layout->addItem(centralWidget);
    d_ptr->centralWidget = centralWidget;
    d_ptr->invert(centralWidget);
    setFiltersChildEvents(true);
}

DialogHelperWidget::~DialogHelperWidget()
{
    delete d_ptr;
}

bool DialogHelperWidget::sceneEventFilter(QGraphicsItem *, QEvent *)
{
    d_ptr->invert(d_ptr->centralWidget);
    return false;
}

void DialogHelperWidgetPrivate::invert(QGraphicsItem *item)
{
    if (!item) {
        return;
    }
    QGraphicsObject *object = item->toGraphicsObject();
    if (object) {
        MWidgetController *controller = qobject_cast<MWidgetController *>(object);
        if (controller) {
            QString styleName = controller->styleName();
            if (hasInvertedStyle(styleName)) {
                controller->setStyleName(styleName + "Inverted");
            } else if (styleName.isEmpty()) {
                QString name = controller->objectName();
                if (hasInvertedStyle(name)) {
                    controller->setStyleName(name + "Inverted");
                }
            }
        }
    }
    foreach (QGraphicsItem *child, item->childItems()) {
        invert(child);
    }
}

// NONMATCHING: the blocks are in another order (bisim equal)
bool DialogHelperWidgetPrivate::hasInvertedStyle(const QString &styleName)
{
    return !styleName.isEmpty() && !styleName.endsWith("Inverted") && !styleName.endsWith("Spacer")
        && !styleName.endsWith("Bar") && !styleName.endsWith("Icon") && !styleName.endsWith("Thumbnail");
}

}
