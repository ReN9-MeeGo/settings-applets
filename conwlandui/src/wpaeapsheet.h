#ifndef WPAEAPSHEET_H
#define WPAEAPSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WpaEapSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WpaEapSheet(const QString &);
    virtual ~WpaEapSheet();
    virtual QList<MWidget *> configurationWidgets();    // ?

public:
    void properties() const;    // ?

private:
    // members: see notes
};

}

#endif
