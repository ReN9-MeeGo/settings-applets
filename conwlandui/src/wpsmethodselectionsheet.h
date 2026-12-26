#ifndef WPSMETHODSELECTIONSHEET_H
#define WPSMETHODSELECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;
class WifiProtectedSetupProcess;

class WpsMethodSelectionSheet : public SimpleSheet
{
    Q_OBJECT

public:
    WpsMethodSelectionSheet(WifiProtectedSetupProcess *, InternetAccessPoint *, QString);
    virtual ~WpsMethodSelectionSheet();
    virtual void createContent();    // ?

public slots:
    void activatePinMode();
    void activatePushButtonMode();
    void skip();

public:
    void isSkipped();    // ?

private:
    // members: see notes
};

class WpsMethodSelectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~WpsMethodSelectionSheetPrivate();

private:
    // members: see notes
};

}

#endif
