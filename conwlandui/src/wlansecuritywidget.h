#ifndef WLANSECURITYWIDGET_H
#define WLANSECURITYWIDGET_H

#include <MWidget>

class QGraphicsItem;

namespace ConnUi {

class PropertyEditorManager;

class WlanSecurityWidgetPrivate;

class WlanSecurityWidget : public MWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    WlanSecurityWidget(PropertyEditorManager *manager, QGraphicsItem *parent);
    virtual ~WlanSecurityWidget();

public slots:
    void networkModeChanged(bool adhoc);

private:
    WlanSecurityWidgetPrivate *d_ptr;    // 0x1c
};

}

#endif
