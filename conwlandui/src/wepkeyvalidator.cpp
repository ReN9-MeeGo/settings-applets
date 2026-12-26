#include "wepkeyvalidator.h"
#include <simpleinformationbanner.h>
#include <QPointer>
#include <QRegExp>

namespace ConnUi {

class WepKeyValidatorPrivate
{
public:
    QPointer<SimpleInformationBanner> lengthBanner;
    QPointer<SimpleInformationBanner> asciiBanner;
};

WepKeyValidator::WepKeyValidator(QObject *parent)
    : QValidator(parent),
      d_ptr(new WepKeyValidatorPrivate)
{
}

WepKeyValidator::~WepKeyValidator()
{
    delete d_ptr;
}

QValidator::State WepKeyValidator::validate(QString &input, int &) const
{
    WepKeyValidatorPrivate *d = d_ptr;
    static const QRegExp notAscii("[^\\x0000-\\x007F]");
    if (input.size() > 26) {
        if (!d->lengthBanner) {
            d->lengthBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_max_char"));
        }
        return Invalid;
    }
    if (input.contains(notAscii)) {
        if (!d->asciiBanner) {
            d->asciiBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_only_ascii"));
        }
        return Invalid;
    }
    return Acceptable;
}

}
