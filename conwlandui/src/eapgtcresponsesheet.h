#ifndef EAPGTCRESPONSESHEET_H
#define EAPGTCRESPONSESHEET_H

#include <QString>
#include "simplesheet.h"

namespace ConnUi {

class EapGtcResponseSheetPrivate;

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
    EapGtcResponseSheetPrivate *d_ptr;
};

}

#endif
