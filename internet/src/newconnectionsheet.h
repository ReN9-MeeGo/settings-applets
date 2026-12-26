#ifndef NEWCONNECTIONSHEET_H
#define NEWCONNECTIONSHEET_H

#include "internetaccesspoint.h"
#include "simplesheet.h"

class MWidget;

namespace ConnUi {

class InternetAccessPointEditorInterface;

class NewConnectionSheet : public SimpleSheet    // sizeof 0x34
{
    Q_OBJECT

public:
    NewConnectionSheet(InternetAccessPoint iap, InternetAccessPointEditorInterface *editor);
    virtual ~NewConnectionSheet();
    virtual void accept();
    virtual void reject();

private slots:
    void advancedSettingsActivated();

public:
    void initWidget();

private:
    InternetAccessPoint accessPoint;    // 0x20
    InternetAccessPointEditorInterface *editor;    // 0x2c
    MWidget *editorWidget;    // 0x30
};

}

#endif
