#ifndef SPINNERWIDGET_H
#define SPINNERWIDGET_H

#include <QGraphicsWidget>

class MProgressIndicator;

//! Transparent widget over the whole window with a big spinner in the middle.
class SpinnerWidget : public QGraphicsWidget // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit SpinnerWidget(QGraphicsItem *parent = 0);
    virtual ~SpinnerWidget();

    virtual QRectF boundingRect() const;

public slots:
    virtual void showIt();
    virtual void hideIt();

private:
    void createSpinner();

    MProgressIndicator *spinner;    // 0x18
};

#endif
