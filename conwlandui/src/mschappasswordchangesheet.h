#ifndef MSCHAPPASSWORDCHANGESHEET_H
#define MSCHAPPASSWORDCHANGESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "easywlansheet.h"

namespace ConnUi {

class InternetAccessPoint;

class MschapPasswordChangeSheet : public EasyWlanSheet
{
    Q_OBJECT
    Q_PROPERTY(QString username READ username WRITE setUsername)
    Q_PROPERTY(QString password READ password WRITE setPassword)
    Q_PROPERTY(QString newPassword READ newPassword)
    Q_PROPERTY(InternetAccessPoint internetAccessPoint READ internetAccessPoint)

public:
    explicit MschapPasswordChangeSheet(const InternetAccessPoint &);
    virtual ~MschapPasswordChangeSheet();
    virtual void done(bool);    // ?
    virtual void configurationWidgets();    // ?

public:
    void setUsername(const QString &);
    void setPassword(const QString &);
    InternetAccessPoint internetAccessPoint() const;
    QString newPassword() const;
    QString password() const;
    QString username() const;

private:
    // members: see notes
};

class MschapPasswordChangeSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~MschapPasswordChangeSheetPrivate();

public slots:
    void checkCredentials();

public:
    void createPasswordTextEdit();    // ?

private:
    // members: see notes
};

}

#endif
