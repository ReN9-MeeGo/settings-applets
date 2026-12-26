#ifndef WIFIPROTECTEDSETUPSHEET_H
#define WIFIPROTECTEDSETUPSHEET_H

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class InternetAccessPoint;
class WifiProtectedSetupProcess;

class WifiProtectedSetupSheetPrivate;

class WifiProtectedSetupSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    WifiProtectedSetupSheet(WifiProtectedSetupProcess *, InternetAccessPoint *, QString);
    virtual ~WifiProtectedSetupSheet();

public slots:
    virtual void done(bool result);

public:
    virtual QList<MWidget *> configurationWidgets();

private:
    WifiProtectedSetupSheetPrivate *d_ptr;
};

}

#endif
