#ifndef INTERNETADDRESSVALIDATOR_H
#define INTERNETADDRESSVALIDATOR_H

#include <QObject>
#include <QString>
#include <QValidator>

namespace ConnUi {

class InternetAddressValidatorPrivate;

class InternetAddressValidator : public QValidator    // sizeof 0xc
{
    Q_OBJECT
    Q_PROPERTY(bool domainNameAllowed READ isDomainNameAllowed WRITE setDomainNameAllowed)

public:
    explicit InternetAddressValidator(QObject *);
    virtual ~InternetAddressValidator();
    virtual State validate(QString &, int &) const;

public:
    bool isDomainNameAllowed() const;
    void setDomainNameAllowed(bool);

private:
    InternetAddressValidatorPrivate *d_ptr;
};

}

#endif
