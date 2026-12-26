#ifndef WPAPSKSHEET_H
#define WPAPSKSHEET_H

#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WpaPskSheetPrivate;

class WpaPskSheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WpaPskSheet(const QString &);
    virtual ~WpaPskSheet();
    virtual void done(bool);
    virtual QList<MWidget *> configurationWidgets();

public:
    QString wpaPsk();

private:
    WpaPskSheetPrivate *d_ptr;
};

}

#endif
