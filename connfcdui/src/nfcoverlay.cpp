#include "nfcoverlay.h"
#include "nfcoverlay_p.h"
#include <MScene>
#include <MSceneManager>
#include <MTheme>
#include <QGraphicsView>
#include <QPropertyAnimation>
#include <QTimer>

namespace ConnUi {

void NfcOverlay::enterDisplayEvent()
{
    if (!d_ptr->item) {
        d_ptr->item = new IndicationItem(0);
        d_ptr->item->setVisible(d_ptr->active);
        scene()->addItem(d_ptr->item);
        if (d_ptr->active) {
            d_ptr->show();
        }
    }
}

IndicationItem::IndicationItem(QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent),
      factor(0)
{
    MTheme *theme = MTheme::instance();
    landscapePixmap = theme->pixmap("meegotouch-nfc-banner-landscape");
    portraitPixmap = theme->pixmap("meegotouch-nfc-banner-portrait");
    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);
}

IndicationItem::~IndicationItem()
{
    MTheme::releasePixmap(landscapePixmap);
    landscapePixmap = 0;
    MTheme::releasePixmap(portraitPixmap);
    portraitPixmap = 0;
}

void NfcOverlay::showIndication()
{
    d_ptr->active = true;
    show();
    raise();
    d_ptr->show();
}

void NfcOverlayPrivate::show()
{
    if (!item) {
        return;
    }
    timer->start();
    item->setVisible(true);
    updateWindowMask();
    delete animation;
    animation = new QPropertyAnimation(item, "visibilityFactor");
    animation->setDuration(200);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start();
}

void NfcOverlayPrivate::updateWindowMask()
{
    if (!active) {
        return;
    }
    if (item) {
        item->setOrientationAngle(window->sceneManager()->orientationAngle());
    }
    QSize size = window->sceneManager()->visibleSceneSize();
    if (item) {
        size.setHeight(item->pixmap().height());
    }
    QPoint position(0, 0);
    switch (window->sceneManager()->orientationAngle()) {
    case M::Angle90:
        size.transpose();
        position.setX(window->width() - size.width());
        break;
    case M::Angle180:
        position.setY(window->rect().height() - size.height());
        break;
    case M::Angle270:
        size.transpose();
        break;
    default:
        break;
    }
    window->setMask(QRegion(QRect(position, size)));
}

void IndicationItem::setOrientationAngle(M::OrientationAngle angle)
{
    this->angle = angle;
    switch (angle) {
    case M::Angle90:
        setPixmap(*portraitPixmap);
        setRotation(90);
        break;
    case M::Angle180:
        setPixmap(*landscapePixmap);
        setRotation(180);
        break;
    case M::Angle270:
        setPixmap(*portraitPixmap);
        setRotation(270);
        break;
    default:
        setPixmap(*landscapePixmap);
        setRotation(0);
        break;
    }
    setVisibilityFactor(visibilityFactor());
}

void IndicationItem::setVisibilityFactor(float visibilityFactor)
{
    factor = visibilityFactor;
    if (!scene() || scene()->views().count() <= 0) {
        qWarning("IndicationItem: setting orientation when not yet in view!");
        return;
    }
    MWindow *window = qobject_cast<MWindow *>(scene()->views()[0]);
    if (!window || !window->sceneManager()) {
        qWarning("IndicationItem: Unble to resolve sceneManager()");
        return;
    }
    QSizeF size = window->sceneManager()->visibleSceneSize();
    qreal height = pixmap().height();
    QPointF position(0, 0);
    switch (angle) {
    case M::Angle90:
        size.transpose();
        position.setX(size.width() + height - height * factor);
        break;
    case M::Angle270:
        size.transpose();
        position.setX(height * factor - height);
        position.setY(size.height());
        break;
    case M::Angle180:
        position.setX(size.width());
        position.setY(size.height() + height - height * factor);
        break;
    default:
        position.setY(height * factor - height);
        break;
    }
    setPos(position);
}

NfcOverlay::NfcOverlay()
    : MWindow(new MSceneManager),
      d_ptr(new NfcOverlayPrivate(this))
{
    setTranslucentBackground(true);
    setAttribute(Qt::WA_X11DoNotAcceptFocus, true);
    setAttribute(Qt::WA_X11NetWmWindowTypeNotification, true);
    setProperty("followsCurrentApplicationWindowOrientation", 1);
    connect(sceneManager(), SIGNAL(orientationAboutToChange(M::Orientation)), d_ptr, SLOT(clearWindowMask()));
    connect(sceneManager(), SIGNAL(orientationChangeFinished(M::Orientation)), d_ptr, SLOT(updateWindowMask()));
}

NfcOverlayPrivate::NfcOverlayPrivate(NfcOverlay *overlay)
    : QObject(overlay),
      window(overlay),
      item(0),
      active(false),
      animation(0),
      timer(new QTimer(this))
{
    timer->setSingleShot(true);
    timer->setInterval(2000);
    connect(timer, SIGNAL(timeout()), overlay, SLOT(hideIndication()));
}

void NfcOverlayPrivate::clearWindowMask()
{
    if (active) {
        window->clearMask();
    }
}

void NfcOverlayPrivate::hide()
{
    if (item) {
        item->setVisible(false);
    }
    window->hide();
    active = false;
    if (animation) {
        animation->deleteLater();
        animation = 0;
    }
}

NfcOverlay::~NfcOverlay()
{
}

void NfcOverlay::hideIndication()
{
    d_ptr->timer->stop();
    if (!d_ptr->active) {
        return;
    }
    if (d_ptr->animation) {
        if (d_ptr->animation->endValue().toFloat() <= 0) {
            return;
        }
        delete d_ptr->animation;
    }
    d_ptr->animation = new QPropertyAnimation(d_ptr->item, "visibilityFactor");
    d_ptr->animation->setDuration(200);
    d_ptr->animation->setEndValue(-0.1);
    d_ptr->animation->start();
    connect(d_ptr->animation, SIGNAL(finished()), d_ptr, SLOT(hide()));
}

qreal IndicationItem::visibilityFactor() const
{
    return factor;
}

}
