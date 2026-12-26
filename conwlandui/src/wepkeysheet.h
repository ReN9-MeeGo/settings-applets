#ifndef WEPKEYSHEET_H
#define WEPKEYSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class WepKeySheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~WepKeySheetPrivate();

public slots:
    void wepKeyChanged();

private:
    // members: see notes
};

class WepKeySheet : public EasyWlanSheet
{
    Q_OBJECT

public:
    explicit WepKeySheet(const QString &);
    virtual ~WepKeySheet();
    virtual void done(bool);    // ?
    virtual void configurationWidgets();    // ?

public:
    void wepKey();    // ?

private:
    // members: see notes
};

}

#endif
