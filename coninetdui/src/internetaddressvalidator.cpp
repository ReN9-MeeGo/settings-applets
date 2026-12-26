#include "internetaddressvalidator.h"
#include <QRegExp>
#include <QStringList>

namespace ConnUi {

class InternetAddressValidatorPrivate
{
public:
    InternetAddressValidatorPrivate() : domainNameAllowed(false) {}

    bool domainNameAllowed;
};

// NONMATCHING: registers and block order (same results in a run with 93498 inputs)
QValidator::State InternetAddressValidator::validate(QString &input, int &) const
{
    QRegExp address("([0-9]{1,3})\\.([0-9]{1,3})\\.([0-9]{1,3})\\.([0-9]{1,3})");
    QRegExp domainName("([a-zA-Z][a-zA-Z0-9-]{0,61}[a-zA-Z]*\\.)+([a-zA-Z]{2,6})");

    if (input.isEmpty()) {
        return Acceptable;
    }
    if (d_ptr->domainNameAllowed) {
        if (domainName.exactMatch(input)) {
            return Acceptable;
        }
        if (domainName.matchedLength() == input.length()) {
            return Intermediate;
        }
    }
    if (address.exactMatch(input)) {
        foreach (QString part, input.split(".")) {
            if (part.toInt() > 255) {
                return Invalid;
            }
        }
        return Acceptable;
    }

    QStringList parts = address.capturedTexts();
    if (address.matchedLength() < input.length()) {
        foreach (QString part, input.split(".")) {
            if (part.isEmpty()) {
                return Intermediate;
            }
        }
        return Invalid;
    }
    for (int i = 1; i < parts.size(); i++) {
        if (parts[i].isEmpty()) {
            return Intermediate;
        }
        bool ok;
        uint value = parts[i].toInt(&ok);
        if (!ok || value > 255) {
            return Invalid;
        }
    }
    return Intermediate;
}

InternetAddressValidator::InternetAddressValidator(QObject *parent)
    : QValidator(parent),
      d_ptr(new InternetAddressValidatorPrivate)
{
}

InternetAddressValidator::~InternetAddressValidator()
{
    delete d_ptr;
    d_ptr = 0;
}

void InternetAddressValidator::setDomainNameAllowed(bool allowed)
{
    d_ptr->domainNameAllowed = allowed;
}

bool InternetAddressValidator::isDomainNameAllowed() const
{
    return d_ptr->domainNameAllowed;
}

}
