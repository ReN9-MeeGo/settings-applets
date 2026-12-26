#ifndef OTHERCONNECTIONSHEET_H
#define OTHERCONNECTIONSHEET_H

#include "easywlansheet.h"

namespace ConnUi {

class OtherConnectionSheetPrivate;

class OtherConnectionSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    OtherConnectionSheet();
    virtual ~OtherConnectionSheet();
    virtual void done(bool);
    virtual QList<MWidget *> configurationWidgets();

public:
    QString ssid();

private:
    OtherConnectionSheetPrivate *d_ptr;
};

}

#endif
