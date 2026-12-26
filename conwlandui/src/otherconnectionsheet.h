#ifndef OTHERCONNECTIONSHEET_H
#define OTHERCONNECTIONSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include "easywlansheet.h"

namespace ConnUi {

class OtherConnectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~OtherConnectionSheetPrivate();

public slots:
    void ssidChanged();

private:
    // members: see notes
};

class OtherConnectionSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    OtherConnectionSheet();
    virtual ~OtherConnectionSheet();
    virtual void done(bool);    // ?
    virtual void configurationWidgets();    // ?

public:
    void ssid();    // ?

private:
    // members: see notes
};

}

#endif
