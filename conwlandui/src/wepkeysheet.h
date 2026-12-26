#ifndef WEPKEYSHEET_H
#define WEPKEYSHEET_H

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WepKeySheetPrivate;

class WepKeySheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WepKeySheet(const QString &);
    virtual ~WepKeySheet();
    virtual void done(bool);
    virtual QList<MWidget *> configurationWidgets();

public:
    QString wepKey();

private:
    WepKeySheetPrivate *d_ptr;
};

}

#endif
