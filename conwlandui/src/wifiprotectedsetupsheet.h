#ifndef WIFIPROTECTEDSETUPSHEET_H
#define WIFIPROTECTEDSETUPSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class InternetAccessPoint;
class WifiProtectedSetupProcess;

class WifiProtectedSetupSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~WifiProtectedSetupSheetPrivate();

public slots:
    void setSecondsRemaining(int secondsRemaining);
    void connecting(const InternetAccessPoint &iap);

public:
    void activateProgressBar();    // ?

private:
    // members: see notes
};

class WifiProtectedSetupSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    WifiProtectedSetupSheet(WifiProtectedSetupProcess *, InternetAccessPoint *, QString);
    virtual ~WifiProtectedSetupSheet();

public slots:
    virtual void done(bool result);

public:
    virtual void configurationWidgets();    // ?

private:
    // members: see notes
};

}

#endif
