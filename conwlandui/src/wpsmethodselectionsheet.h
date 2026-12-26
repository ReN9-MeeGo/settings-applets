#ifndef WPSMETHODSELECTIONSHEET_H
#define WPSMETHODSELECTIONSHEET_H

#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;
class WifiProtectedSetupProcess;

class WpsMethodSelectionSheetPrivate;

class WpsMethodSelectionSheet : public SimpleSheet
{
    Q_OBJECT

public:
    WpsMethodSelectionSheet(WifiProtectedSetupProcess *, InternetAccessPoint *, QString);
    virtual ~WpsMethodSelectionSheet();
    virtual void createContent();

public slots:
    void activatePinMode();
    void activatePushButtonMode();
    void skip();

public:
    bool isSkipped();

private:
    WpsMethodSelectionSheetPrivate *d_ptr;
};

}

#endif
