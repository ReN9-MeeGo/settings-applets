#ifndef WPAPSKSHEET_H
#define WPAPSKSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WpaPskSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~WpaPskSheetPrivate();

public slots:
    void wpaPskKeyChanged();

private:
    // members: see notes
};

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
