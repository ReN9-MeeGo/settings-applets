#include "scrollcanvas.h"

#include <MPannableViewport>
#include <MPhysics2DPanning>
#include <QEasingCurve>
#include <QEvent>
#include <QGestureEvent>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsWidget>
#include <QPanGesture>
#include "scrollcanvas_p.h"

ScrollCanvasPrivate::~ScrollCanvasPrivate()
{
    delete engine;
    engine = 0;
}

void ScrollCanvas::setVerticalOffset(int offset)
{
    Q_D(ScrollCanvas);
    d->verticalOffset = offset;
    setGeometry(geometry());
}

void ScrollCanvas::setGeometry(const QRectF &rect)
{
    if (rect == geometry())
        return;
    Q_D(ScrollCanvas);
    QSizeF offset = unknownSlot77();
    int width = rect.width() - offset.width();
    if (d->engine->scrollingInProgress()) {
        d->engine->cancel();
        updatePosition2(d->engine->endPos());
    }
    int index = d->centerIndex();
    if (index == -1)
        index = 0;
    for (int i = 0; i < d->widgets.count(); ++i) {
        QGraphicsWidget *widget = d->widgets.at(index);
        widget->setGeometry(QRectF(offset.width() + i * width, d->verticalOffset - d->initialScrollPosition,
                                   width, rect.height() - widget->effectiveSizeHint(Qt::PreferredSize).height()));
        index = (index + 1) % d->widgets.count();
    }
    MPannableWidget::setGeometry(rect);
}

void ScrollCanvas::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_D(ScrollCanvas);
    if (physics()->inMotion()) {
        physics()->stop();
        return;
    }
    d->pressPos = event->scenePos().toPoint();
    emit mousePressed(event);
}

void LinearPanningEngine::valueChanged(qreal value)
{
    emit updatePosition((m_startPos + value * (m_endPos - m_startPos)).toPoint());
}

void ScrollCanvas::updatePosition(const QPointF &pos)
{
    Q_D(ScrollCanvas);
    QPointF newPos = pos;
    newPos.setX(newPos.x() + d->position.x());
    updatePosition2(newPos);
}

// NONMATCHING: one float compare has its operands swapped (bisim equal)
void ScrollCanvas::updatePosition2(const QPointF &pos)
{
    Q_D(ScrollCanvas);
    QPointF distance = d->position - pos;
    d->position = pos;
    QSizeF offset = unknownSlot77();
    for (int i = 0; i < d->widgets.count(); ++i) {
        QGraphicsWidget *widget = d->widgets[i];
        QPointF newPos = widget->pos() + distance;
        int count = d->widgets.count();
        int previous = i - 1;
        if (previous == -1)
            previous = count - 1;
        int next = (i + 1) % count;
        if (distance.x() < 0 && offset.width() >= newPos.x() + widget->size().width()) {
            newPos.rx() = d->widgets[previous]->x() + d->widgets[previous]->size().width();
            if (previous > i)
                newPos.rx() += distance.x();
        } else if (distance.x() > 0 && newPos.x() >= size().width()) {
            newPos.rx() = d->widgets[next]->x() - widget->size().width();
            if (next > i)
                newPos.rx() += distance.x();
        }
        int x = qRound(widget->pos().x());
        int width = qRound(widget->size().width());
        bool wasVisible = offset.width() < x + width && x < size().width();
        if (offset.width() < int(newPos.x() + width) && newPos.x() < size().width() && !wasVisible
            && d->notifyReappear)
            emit itemAboutToReappear(widget, distance.x() > 0);
        scrollWidget(i, newPos);
    }
    scroll(distance);
    emit scrollingInProgress();
}

void ScrollCanvas::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    Q_D(ScrollCanvas);
    if (!d->pressPos.isNull()) {
        if (!physics()->inMotion()) {
            QPointF pos = centerItem()->mapFromScene(d->pressPos);
            emit tapped(pos.toPoint());
        }
        d->pressPos = QPoint();
    }
    emit mouseReleased(event);
}

QGraphicsWidget *ScrollCanvas::centerItem()
{
    Q_D(ScrollCanvas);
    return d->widgets[d->centerIndex()];
}

void ScrollCanvas::scrollWidget(int index, QPointF pos)
{
    Q_D(ScrollCanvas);
    d->widgets[index]->setPos(pos);
}

LinearPanningEngine::LinearPanningEngine() :
    QObject(0),
    m_timeLine(new QTimeLine(1000))
{
    m_timeLine->setUpdateInterval(16);
    connect(m_timeLine, SIGNAL(valueChanged(qreal)), this, SLOT(valueChanged(qreal)));
    connect(m_timeLine, SIGNAL(stateChanged(QTimeLine::State)), this, SLOT(stateChanged(QTimeLine::State)));
}

LinearPanningEngine::~LinearPanningEngine()
{
    delete m_timeLine;
    m_timeLine = 0;
}

ScrollCanvasPrivate::ScrollCanvasPrivate(ScrollCanvas *q) :
    engine(new LinearPanningEngine),
    verticalOffset(0),
    initialScrollPosition(0),
    panning(false),
    panCount(1),
    notifyReappear(true),
    panningEnabled(true),
    direction(ScrollCanvas::BothPanning),
    axis(NoAxis),
    q_ptr(q)
{
}

void LinearPanningEngine::start(const QPointF &startPos, const QPointF &endPos)
{
    m_startPos = startPos;
    m_endPos = endPos;
    m_timeLine->setDuration(400);
    m_timeLine->setEasingCurve(QEasingCurve::OutQuint);
    m_timeLine->start();
}

ScrollCanvas::ScrollCanvas(const QVector<QGraphicsWidget*> &widgets, int verticalOffset, ScrollCanvasPrivate *dd,
                           QGraphicsItem *parent) :
    MPannableWidget(parent),
    d_ptr(dd)
{
    if (!d_ptr)
        d_ptr = new ScrollCanvasPrivate(this);
    Q_D(ScrollCanvas);
    d->widgets = widgets;
    for (int i = 0; i < widgets.count(); ++i) {
        d->widgets[i]->setParentItem(this);
        d->widgets[i]->setZValue(0);
    }
    setFlags(QGraphicsItem::ItemClipsChildrenToShape);
    connect(d->engine, SIGNAL(scrollingStopped()), this, SIGNAL(scrollingStopped()));
    connect(d->engine, SIGNAL(updatePosition(const QPointF&)), this, SLOT(updatePosition2(const QPointF&)));
    setVerticalOffset(verticalOffset);
    setPanDirection(0);
    grabGesture(Qt::PanGesture);
}

void LinearPanningEngine::cancel()
{
    bool inProgress = scrollingInProgress();
    m_timeLine->stop();
    if (inProgress)
        emit scrollingStopped();
}

bool LinearPanningEngine::scrollingInProgress()
{
    return m_timeLine->state() == QTimeLine::Running;
}

void LinearPanningEngine::stateChanged(QTimeLine::State state)
{
    if (state == QTimeLine::NotRunning)
        emit scrollingStopped();
}

ScrollCanvas::~ScrollCanvas()
{
    delete d_ptr;
    d_ptr = 0;
}

MPannableViewport *ScrollCanvas::parentViewport()
{
    MPannableViewport *viewport = 0;
    QGraphicsWidget *parent = parentWidget();
    while (parent && !viewport) {
        viewport = qobject_cast<MPannableViewport*>(parent);
        parent = parent->parentWidget();
    }
    return viewport;
}

void ScrollCanvas::setInitialScrollPosition(int position)
{
    Q_D(ScrollCanvas);
    d->initialScrollPosition = position;
    setGeometry(geometry());
}

void ScrollCanvas::setPanningEnabled(bool enabled)
{
    Q_D(ScrollCanvas);
    d->panningEnabled = enabled;
    if (enabled)
        grabGesture(Qt::PanGesture);
    else
        ungrabGesture(Qt::PanGesture);
}

void ScrollCanvas::updateGeometry()
{
    MPannableWidget::updateGeometry();
}

void ScrollCanvas::panGestureEvent(QGestureEvent *event, QPanGesture *panGesture)
{
    Q_D(ScrollCanvas);
    d->pressPos = QPoint();
    QPointF pos = mapFromScene(event->mapToGraphicsScene(panGesture->hotSpot() + panGesture->offset()));
    QPointF lastPos = mapFromScene(event->mapToGraphicsScene(panGesture->hotSpot() + panGesture->lastOffset()));
    if (panGesture->state() == Qt::GestureStarted) {
        if (qAbs(int(pos.x() - lastPos.x())) > qAbs(int(pos.y() - lastPos.y())))
            d->axis = ScrollCanvasPrivate::HorizontalAxis;
        else
            d->axis = ScrollCanvasPrivate::VerticalAxis;
    }
    if (d->axis == ScrollCanvasPrivate::VerticalAxis) {
        MPannableWidget::panGestureEvent(event, panGesture);
        return;
    }
    event->accept(panGesture);
    if (panGesture->state() == Qt::GestureStarted) {
        if (d->panning)
            return;
        d->panCount = 1;
        d->panning = true;
    } else if (panGesture->state() == Qt::GestureFinished) {
        if (!d->panning) {
            MPannableWidget::panGestureEvent(event, panGesture);
            return;
        }
        d->panning = false;
    }
    int distance = pos.x() - lastPos.x();
    if (qAbs(distance) > 10) {
        if (d->panCount <= 0)
            d->panCount = 1;
        if (qAbs(distance / d->panCount) > 10) {
            if (distance < 0)
                scrollHorizontally(false, true);
            else
                scrollHorizontally(true, true);
        }
    }
    ++d->panCount;
}

void ScrollCanvas::scrollHorizontally(bool left, bool notify)
{
    Q_D(ScrollCanvas);
    emit panGestureRecognized();
    if (d->engine->scrollingInProgress())
        return;
    if ((!left && d->direction & RightPanning) || (left && d->direction & LeftPanning)) {
        int distance = d->widgets[0]->size().width();
        if (left)
            distance = -distance;
        emit scrollingStarted(left);
        d->engine->start(d->position, QPointF(d->position.x() + distance, d->position.y()));
        d->notifyReappear = notify;
    }
}

bool ScrollCanvas::event(QEvent *event)
{
    if (event->type() == QEvent::TouchBegin) {
        event->accept();
        return true;
    }
    return MPannableWidget::event(event);
}

QSizeF ScrollCanvas::sizeHint(Qt::SizeHint which, const QSizeF &constraint) const
{
    Q_UNUSED(which);
    Q_UNUSED(constraint);
    Q_D(const ScrollCanvas);
    return d->widgets.at(0)->preferredSize();
}

void ScrollCanvas::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    emit mouseMoved(event);
}

int ScrollCanvasPrivate::centerIndex() const
{
    Q_Q(const ScrollCanvas);
    QPointF center(q->size().width() / 2, q->size().height() / 2);
    for (int i = 0; i < widgets.count(); ++i) {
        if (widgets.at(i)->x() <= center.x()) {
            if (center.x() <= widgets.at(i)->size().width() + widgets.at(i)->x())
                return i;
#ifndef NON_MATCHING
            if (center.x() < widgets.at(i + 1)->x())
#else
            if (i + 1 < widgets.count() && center.x() < widgets.at(i + 1)->x())
#endif
                return i;
        }
    }
    return -1;
}

QPointF LinearPanningEngine::endPos()
{
    return m_endPos;
}

void ScrollCanvas::setPanningDirection(ScrollCanvas::PanningDirection direction)
{
    Q_D(ScrollCanvas);
    d->direction = direction;
}

void ScrollCanvas::scroll(QPointF distance)
{
    Q_UNUSED(distance);
}
