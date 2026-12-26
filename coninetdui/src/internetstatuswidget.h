#ifndef INTERNETSTATUSWIDGET_H
#define INTERNETSTATUSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MListItem>

class QGraphicsItem;

namespace ConnUi {

class InternetStatusWidget : public MListItem    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit InternetStatusWidget(QGraphicsItem *);
    virtual ~InternetStatusWidget();
    virtual void enterDisplayEvent();
    virtual void exitDisplayEvent();

private:
    // members: see notes
};

}

#endif
