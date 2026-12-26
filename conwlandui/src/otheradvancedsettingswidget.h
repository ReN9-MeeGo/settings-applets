#ifndef OTHERADVANCEDSETTINGSWIDGET_H
#define OTHERADVANCEDSETTINGSWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class OtherAdvancedSettingsWidget : public SimpleFrame
{
    Q_OBJECT

public:
    OtherAdvancedSettingsWidget(PropertyEditorManager *, MWidget *);
    virtual ~OtherAdvancedSettingsWidget();

public:
    void initWidget();    // ?
    void hasSettings() const;    // ?

private:
    // members: see notes
};

}

#endif
