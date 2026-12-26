#ifndef INTERNETADVANCEDSETTINGSWIDGET_H
#define INTERNETADVANCEDSETTINGSWIDGET_H

#include "internetaccesspoint.h"
#include <DcpWidget>

namespace ConnUi {

class InternetAccessPointEditorInterface;
class InternetAddressEditorWidget;
class ProxyEditorWidget;

class InternetAdvancedSettingsWidget : public DcpWidget
{
    Q_OBJECT

public:
    InternetAdvancedSettingsWidget(const InternetAccessPoint &iap, InternetAccessPointEditorInterface *editor);
    virtual ~InternetAdvancedSettingsWidget();
    virtual bool back();

public:
    void initWidget();

private:
    InternetAccessPoint accessPoint;    // 0x20
    InternetAccessPointEditorInterface *editor;    // 0x2c
    ProxyEditorWidget *proxyEditor;    // 0x30
    InternetAddressEditorWidget *addressEditor;    // 0x34
};

}

#endif
