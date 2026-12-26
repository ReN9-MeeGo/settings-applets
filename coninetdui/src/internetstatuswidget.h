#ifndef INTERNETSTATUSWIDGET_H
#define INTERNETSTATUSWIDGET_H

#include <MListItem>

class QGraphicsItem;

namespace ConnUi {

class InternetStatusWidgetPrivate;

class InternetStatusWidget : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit InternetStatusWidget(QGraphicsItem *parent = 0);
    virtual ~InternetStatusWidget();
    virtual void enterDisplayEvent();
    virtual void exitDisplayEvent();

private:
    InternetStatusWidgetPrivate *d_ptr;
};

}

#endif
