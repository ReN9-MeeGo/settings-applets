#ifndef ADVANCEDSETTINGSSHEET_H
#define ADVANCEDSETTINGSSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;
class InternetAccessPointEditorInterface;

class AdvancedSettingsSheet : public SimpleSheet    // sizeof 0x38
{
    Q_OBJECT

public:
    AdvancedSettingsSheet(const InternetAccessPoint &, InternetAccessPointEditorInterface *);
    virtual ~AdvancedSettingsSheet();
    virtual void accept();    // ?
    virtual void reject();    // ?

public:
    void validateSettings();    // ?
    void initWidget();    // ?

private:
    // members: see notes
};

}

#endif
