#ifndef WEPKEYSEDITWIDGET_H
#define WEPKEYSEDITWIDGET_H

#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class WepKeysEditWidgetPrivate;

class WepKeysEditWidget : public SimpleFrame
{
    Q_OBJECT

public:
    WepKeysEditWidget(PropertyEditorManager *manager, MWidget *parent = 0);
    virtual ~WepKeysEditWidget();

public:
    void initWidget();

private:
    Q_DISABLE_COPY(WepKeysEditWidget)
    WepKeysEditWidgetPrivate *d_ptr;    // 0x20
};

}

#endif
