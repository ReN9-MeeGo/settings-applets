#ifndef WIFIPROTECTEDSETUPSHEET_H
#define WIFIPROTECTEDSETUPSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class InternetAccessPoint;
class WifiProtectedSetupProcess;

class WifiProtectedSetupSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    WifiProtectedSetupSheet(WifiProtectedSetupProcess *, InternetAccessPoint *, QString);
    virtual ~WifiProtectedSetupSheet();

public slots:
    virtual void done(bool result);

public:
    virtual QList<MWidget *> configurationWidgets();    // ?

private:
    // members: see notes
};

}

#endif
