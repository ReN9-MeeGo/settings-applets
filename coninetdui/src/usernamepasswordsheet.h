#ifndef USERNAMEPASSWORDSHEET_H
#define USERNAMEPASSWORDSHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;

class UsernamePasswordSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~UsernamePasswordSheetPrivate();

private:
    // members: see notes
};

class UsernamePasswordSheet : public SimpleSheet
{
    Q_OBJECT

public:
    explicit UsernamePasswordSheet(const InternetAccessPoint &);
    virtual ~UsernamePasswordSheet();
    virtual void createContent();    // ?

public:
    void setUsername(const QString &);
    void setPassword(const QString &);
    void username() const;    // ?
    void password() const;    // ?
    void promptPassword() const;    // ?
    void setPromptPassword(bool);

private:
    // members: see notes
};

}

#endif
