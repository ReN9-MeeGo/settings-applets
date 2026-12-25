#ifndef SCROLLCANVAS_H
#define SCROLLCANVAS_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MPannableWidget>
#include <QGraphicsWidget>
#include <QObject>
#include <QPoint>
#include <QTimeLine>
#include <QVector>
#include <Qt>

class QEvent;
class QGestureEvent;
class QGraphicsItem;
class QGraphicsSceneMouseEvent;
class QPanGesture;
class QPointF;
class QRectF;
class QSizeF;
class ScrollCanvasPrivate;

class Q_DECL_EXPORT LinearPanningEngine : public QObject    // sizeof 0x1c
{
    Q_OBJECT

public:
    LinearPanningEngine();
    virtual ~LinearPanningEngine();

signals:
    void updatePosition(const QPointF &pos);
    void scrollingStopped();

private slots:
    void valueChanged(qreal);
    void stateChanged(QTimeLine::State);

public:
    void start(const QPointF &, const QPointF &);    // ?
    void cancel();    // ?
    void scrollingInProgress();    // ?
    void endPos();    // ?

private:
    // members: see notes
};

class Q_DECL_EXPORT ScrollCanvas : public MPannableWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    enum PanningDirection { PanningDirection_0 };    // values unknown

public:
    ScrollCanvas(QVector<QGraphicsWidget*> const &, int, ScrollCanvasPrivate *, QGraphicsItem *);
    virtual ~ScrollCanvas();
    virtual bool event(QEvent *);
    virtual void setGeometry(const QRectF &);
    virtual QSizeF sizeHint(Qt::SizeHint, const QSizeF &) const;
    virtual void updateGeometry();
    virtual void panGestureEvent(QGestureEvent *, QPanGesture *);
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *);
    virtual void setVerticalOffset(int);    // ?
    virtual void setInitialScrollPosition(int);    // ?
    virtual void scrollHorizontally(bool, bool);    // ?
    virtual QPointF unknownSlot77() { return QPointF(); }    // name and parameters are unknown
    virtual void scrollWidget(int, QPointF);    // ?
    virtual void scroll(QPointF);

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
    void centerItem();    // ?
    void parentViewport();    // ?
    void setPanningEnabled(bool);
    void setPanningDirection(ScrollCanvas::PanningDirection);

private:
    // members: see notes
};

class ScrollCanvasPrivate
{

public:
    virtual ~ScrollCanvasPrivate();

private:
    // members: see notes
};

#endif
