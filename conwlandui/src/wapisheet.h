#ifndef WAPISHEET_H
#define WAPISHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "certificatemodel.h"
#include "easywlansheet.h"

namespace ConnUi {

class WapiSheet : public EasyWlanSheet
{
    Q_OBJECT
    Q_ENUMS(Type)

public:
    enum Type { PreSharedKey = 0, Certificate = 1 };

public:
    WapiSheet(const QString &, WapiSheet::Type);
    virtual ~WapiSheet();
    virtual void done(bool);    // ?
    virtual QList<MWidget *> configurationWidgets();    // ?

public:
    void properties() const;    // ?

private:
    // members: see notes
};

}

#endif
