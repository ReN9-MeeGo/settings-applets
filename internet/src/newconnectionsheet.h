#ifndef NEWCONNECTIONSHEET_H
#define NEWCONNECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "internetaccesspoint.h"
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPointEditorInterface;

class NewConnectionSheet : public SimpleSheet    // sizeof 0x34
{
    Q_OBJECT

public:
    NewConnectionSheet(InternetAccessPoint, InternetAccessPointEditorInterface *);
    virtual ~NewConnectionSheet();
    virtual void accept();    // ?
    virtual void reject();    // ?

private slots:
    void advancedSettingsActivated();

public:
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
