#include "ssidvalidator.h"
#include <simpleinformationbanner.h>
#include <QPointer>
#include <QRegExp>

namespace ConnUi {

class SSIDValidatorPrivate
{
public:
    QPointer<SimpleInformationBanner> lengthBanner;
    QPointer<SimpleInformationBanner> asciiBanner;
};

SSIDValidator::SSIDValidator(QObject *parent)
    : QValidator(parent),
      d_ptr(new SSIDValidatorPrivate)
{
}

SSIDValidator::~SSIDValidator()
{
    delete d_ptr;
}

QValidator::State SSIDValidator::validate(QString &input, int &) const
{
    SSIDValidatorPrivate *d = d_ptr;
    static const QRegExp notAscii("[^\\x0000-\\x007F]");
    if (input.contains(notAscii)) {
        if (!d->asciiBanner) {
            d->asciiBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_only_ascii"));
        }
        return Invalid;
    }
    if (input.size() > 32) {
        if (!d->lengthBanner) {
            d->lengthBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_max_char"));
        }
        return Invalid;
    }
    return Acceptable;
}

}
