#ifndef ADVANCEDSETTINGSSHEET_H
#define ADVANCEDSETTINGSSHEET_H

#include "internetaccesspoint.h"
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPointEditorInterface;
class InternetAddressEditorWidget;
class ProxyEditorWidget;

class AdvancedSettingsSheet : public SimpleSheet    // sizeof 0x38
{
    Q_OBJECT

public:
    AdvancedSettingsSheet(const InternetAccessPoint &iap, InternetAccessPointEditorInterface *editor);
    virtual ~AdvancedSettingsSheet();
    virtual void accept();
    virtual void reject();

public:
    bool validateSettings();
    void initWidget();

private:
    InternetAccessPoint accessPoint;    // 0x20
    InternetAccessPointEditorInterface *editor;    // 0x2c
    ProxyEditorWidget *proxyEditor;    // 0x30
    InternetAddressEditorWidget *addressEditor;    // 0x34
};

}

#endif
