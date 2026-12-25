#include "spinnerwidget.h"
#include <MApplication>
#include <MProgressIndicator>
#include <MScene>
#include <MWindow>

void SpinnerWidget::showIt()
{
    if (!spinner) {
        createSpinner();
    }
    if (spinner) {
        setVisible(true);
        spinner->setVisible(true);
    }
}

void SpinnerWidget::createSpinner()
{
    static MWindow *window = MApplication::instance()->activeWindow();
    if (window) {
        int width = window->width();
        int height = window->height();

        spinner = new MProgressIndicator(0, MProgressIndicator::spinnerType);
        spinner->setUnknownDuration(true);
        spinner->setStyleName("CommonLargeSpinnerInverted");
        spinner->setZValue(zValue() + 1);
        window->scene()->addItem(spinner);
        spinner->setPos(QPointF((width - spinner->size().width()) / 2, (height - spinner->size().height()) / 2));
        setVisible(false);
    }
}

SpinnerWidget::SpinnerWidget(QGraphicsItem *parent) :
    QGraphicsWidget(parent),
    spinner(0)
{
    setObjectName("SpinnerWidget");
    setContentsMargins(0, 0, 0, 0);
    setPos(QPointF(0, 0));
    setZValue(33);
}

SpinnerWidget::~SpinnerWidget()
{
}

void SpinnerWidget::hideIt()
{
    if (spinner) {
        setVisible(false);
        spinner->setVisible(false);
    }
}

QRectF SpinnerWidget::boundingRect() const
{
    static MWindow *window = MApplication::instance()->activeWindow();
    if (window) {
        return QRectF(0, 0, window->width(), window->height());
    }
    return QRectF(0, 0, 856, 460);
}
