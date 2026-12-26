#ifndef NFCOVERLAY_P_H
#define NFCOVERLAY_P_H

#include <MNamespace>
#include <QGraphicsPixmapItem>
#include <QObject>

class QGraphicsItem;
class QPropertyAnimation;
class QTimer;

namespace ConnUi {

class NfcOverlay;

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
    const QPixmap *landscapePixmap;    // 0x10
    const QPixmap *portraitPixmap;     // 0x14
    qreal factor;                      // 0x18
    M::OrientationAngle angle;         // 0x1c
};

class NfcOverlayPrivate : public QObject    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit NfcOverlayPrivate(NfcOverlay *);
    virtual ~NfcOverlayPrivate() {}

public slots:
    void updateWindowMask();
    void clearWindowMask();
    void show();
    void hide();

public:
    NfcOverlay *window;               // 0x8
    IndicationItem *item;             // 0xc
    bool active;                      // 0x10
    QPropertyAnimation *animation;    // 0x14
    QTimer *timer;                    // 0x18
};

}

#endif
