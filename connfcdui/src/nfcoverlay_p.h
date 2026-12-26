#ifndef NFCOVERLAY_P_H
#define NFCOVERLAY_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MNamespace>
#include <QGraphicsPixmapItem>
#include <QObject>

class QGraphicsItem;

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
    // members: see notes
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

private:
    // members: see notes
};

}

#endif
