#ifndef EAPGTCRESPONSESHEET_H
#define EAPGTCRESPONSESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class EapGtcResponseSheet : public SimpleSheet
{
    Q_OBJECT
    Q_PROPERTY(QString response READ response)
    Q_PROPERTY(QString connectionName READ connectionName WRITE setConnectionName)

public:
    explicit EapGtcResponseSheet(const QString &);
    virtual ~EapGtcResponseSheet();

public:
    QString response() const;
    void setConnectionName(const QString &);
    QString connectionName() const;

private:
    // members: see notes
};

class EapGtcResponseSheetPrivate : public QObject    // sizeof 0x1c
{
    Q_OBJECT

public:
    explicit EapGtcResponseSheetPrivate(EapGtcResponseSheet *);
    virtual ~EapGtcResponseSheetPrivate();

public:
    void createContent();    // ?

private:
    // members: see notes
};

}

#endif
