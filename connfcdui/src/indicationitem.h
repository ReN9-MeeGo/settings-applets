#ifndef INDICATIONITEM_H
#define INDICATIONITEM_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QGraphicsPixmapItem>
#include <QObject>

class QGraphicsItem;

namespace ConnUi {

class IndicationItem : public QObject, public QGraphicsPixmapItem    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(qreal visibilityFactor READ visibilityFactor WRITE setVisibilityFactor)

public:
    explicit IndicationItem(QGraphicsItem *);
    virtual ~IndicationItem();

public:
    void setOrientationAngle(M::OrientationAngle);
    void setVisibilityFactor(float);
    qreal visibilityFactor() const;

private:
    // members: see notes
};

}

#endif
