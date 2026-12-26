#ifndef INTERNETADDRESSVALIDATOR_H
#define INTERNETADDRESSVALIDATOR_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class InternetAddressValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool domainNameAllowed READ domainNameAllowed WRITE setDomainNameAllowed)

public:
    explicit InternetAddressValidator(QObject *);
    virtual ~InternetAddressValidator();
    virtual State validate(QString &, int &) const;

public:
    void isDomainNameAllowed() const;    // ?
    void setDomainNameAllowed(bool);

private:
    // members: see notes
};

}

#endif
