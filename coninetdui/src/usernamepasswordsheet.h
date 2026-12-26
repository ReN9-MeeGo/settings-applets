#ifndef USERNAMEPASSWORDSHEET_H
#define USERNAMEPASSWORDSHEET_H

#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class InternetAccessPoint;
class UsernamePasswordSheetPrivate;

class UsernamePasswordSheet : public SimpleSheet
{
    Q_OBJECT

public:
    explicit UsernamePasswordSheet(const InternetAccessPoint &);
    virtual ~UsernamePasswordSheet();
    virtual void createContent();

public:
    void setUsername(const QString &);
    void setPassword(const QString &);
    QString username() const;
    QString password() const;
    bool promptPassword() const;
    void setPromptPassword(bool);

private:
    UsernamePasswordSheetPrivate *d_ptr;
};

}

#endif
