#ifndef SCROLLCANVAS_H
#define SCROLLCANVAS_H

#include <MPannableWidget>
#include <QObject>
#include <QPoint>
#include <QPointF>
#include <QTimeLine>
#include <QVector>

class MPannableViewport;
class QEvent;
class QGestureEvent;
class QGraphicsItem;
class QGraphicsSceneMouseEvent;
class QGraphicsWidget;
class QPanGesture;
class ScrollCanvasPrivate;

class Q_DECL_EXPORT LinearPanningEngine : public QObject    // sizeof 0x1c
{
    Q_OBJECT

public:
    LinearPanningEngine();
    virtual ~LinearPanningEngine();

    void start(const QPointF &startPos, const QPointF &endPos);
    void cancel();
    bool scrollingInProgress();
    QPointF endPos();

signals:
    void updatePosition(const QPointF &pos);
    void scrollingStopped();

private slots:
    void valueChanged(qreal value);
    void stateChanged(QTimeLine::State state);

private:
    QPointF m_startPos;       // 0x08
    QPointF m_endPos;         // 0x10
    QTimeLine *m_timeLine;    // 0x18
};

class Q_DECL_EXPORT ScrollCanvas : public MPannableWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    enum PanningDirection { NoPanning = 0, LeftPanning = 1, RightPanning = 2, BothPanning = 3 };

    ScrollCanvas(const QVector<QGraphicsWidget*> &widgets, int verticalOffset, ScrollCanvasPrivate *dd,
                 QGraphicsItem *parent);
    virtual ~ScrollCanvas();

    virtual bool event(QEvent *event);
    virtual void setGeometry(const QRectF &rect);
    virtual QSizeF sizeHint(Qt::SizeHint which, const QSizeF &constraint) const;
    virtual void updateGeometry();
    virtual void panGestureEvent(QGestureEvent *event, QPanGesture *panGesture);
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *event);

    QGraphicsWidget *centerItem();
    MPannableViewport *parentViewport();
    void setPanningEnabled(bool enabled);
    void setPanningDirection(ScrollCanvas::PanningDirection direction);

signals:
    void itemAboutToReappear(QGraphicsWidget *item, bool fromLeft);
    void panGestureRecognized();
    void scrollingStarted(bool left = bool());
    void scrollingStopped();
    void scrollingInProgress();
    void tapped(QPoint point);
    void mousePressed(QGraphicsSceneMouseEvent *);
    void mouseReleased(QGraphicsSceneMouseEvent *);
    void mouseMoved(QGraphicsSceneMouseEvent *);

private slots:
    virtual void updatePosition(const QPointF &pos);
    void updatePosition2(const QPointF &pos);

public:
    virtual void setVerticalOffset(int offset);
    virtual void setInitialScrollPosition(int position);
    virtual void scrollHorizontally(bool left, bool notify);
    virtual QSizeF unknownSlot77() { return QSizeF(0, 0); }    // name and parameters are unknown
    virtual void scrollWidget(int index, QPointF pos);
    virtual void scroll(QPointF distance);

protected:
    ScrollCanvasPrivate *d_ptr;    // 0x1c

private:
    Q_DECLARE_PRIVATE(ScrollCanvas)
};

#endif
