#ifndef WPAPSKSHEET_H
#define WPAPSKSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WpaPskSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WpaPskSheet(const QString &);
    virtual ~WpaPskSheet();
    virtual void done(bool);    // ?
    virtual void configurationWidgets();    // ?

public:
    void wpaPsk();    // ?

private:
    // members: see notes
};

}

#endif
