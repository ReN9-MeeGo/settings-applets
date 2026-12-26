#ifndef SCROLLCANVAS_P_H
#define SCROLLCANVAS_P_H

#include <QPoint>
#include <QPointF>
#include <QVector>
#include "scrollcanvas.h"

class ScrollCanvasPrivate    // sizeof 0x3c
{
    Q_DECLARE_PUBLIC(ScrollCanvas)

public:
    ScrollCanvasPrivate(ScrollCanvas *q);
    virtual ~ScrollCanvasPrivate();
    int centerIndex() const;

    enum PanAxis { NoAxis, HorizontalAxis, VerticalAxis };

    QPointF position;                                // 0x04
    QVector<QGraphicsWidget*> widgets;               // 0x0c
    LinearPanningEngine *engine;                     // 0x10
    int verticalOffset;                              // 0x14
    int initialScrollPosition;                       // 0x18
    bool panning;                                    // 0x1c
    int panCount;                                    // 0x20, pan events since the gesture started
    QPoint pressPos;                                 // 0x24
    bool notifyReappear;                             // 0x2c
    bool panningEnabled;                             // 0x2d
    ScrollCanvas::PanningDirection direction;        // 0x30
    PanAxis axis;                                    // 0x34
    ScrollCanvas *q_ptr;                             // 0x38
};

#endif
