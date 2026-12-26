#ifndef OTHERADVANCEDSETTINGSWIDGET_H
#define OTHERADVANCEDSETTINGSWIDGET_H

#include "simpleframe.h"

class MWidget;

namespace ConnUi {

class PropertyEditorManager;

class OtherAdvancedSettingsWidgetPrivate;

class OtherAdvancedSettingsWidget : public SimpleFrame
{
    Q_OBJECT

public:
    OtherAdvancedSettingsWidget(PropertyEditorManager *manager, MWidget *parent = 0);
    virtual ~OtherAdvancedSettingsWidget();

public:
    void initWidget();
    bool hasSettings() const;

private:
    Q_DISABLE_COPY(OtherAdvancedSettingsWidget)
    OtherAdvancedSettingsWidgetPrivate *d_ptr;    // 0x20
};

}

#endif
