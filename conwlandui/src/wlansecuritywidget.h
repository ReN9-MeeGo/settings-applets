#ifndef WLANSECURITYWIDGET_H
#define WLANSECURITYWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class PropertyEditorManager;

class WlanSecurityWidgetPrivate;

class WlanSecurityWidget : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    WlanSecurityWidget(PropertyEditorManager *, QGraphicsItem *);
    virtual ~WlanSecurityWidget();

public slots:
    void networkModeChanged(bool adhoc);

private:
    WlanSecurityWidgetPrivate *d_ptr;    // 0x1c
};

}

#endif
