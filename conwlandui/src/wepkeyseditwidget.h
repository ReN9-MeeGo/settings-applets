#ifndef WEPKEYSEDITWIDGET_H
#define WEPKEYSEDITWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class WepKeysEditWidget : public SimpleFrame
{
    Q_OBJECT

public:
    WepKeysEditWidget(PropertyEditorManager *, MWidget *);
    virtual ~WepKeysEditWidget();

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
