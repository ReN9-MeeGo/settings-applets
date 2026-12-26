#include "wpapskvalidator.h"
#include <simpleinformationbanner.h>
#include <QPointer>
#include <QRegExp>

namespace ConnUi {

class WpaPskValidatorPrivate
{
public:
    QPointer<SimpleInformationBanner> lengthBanner;
    QPointer<SimpleInformationBanner> asciiBanner;
};

WpaPskValidator::WpaPskValidator(QObject *parent)
    : QValidator(parent),
      d_ptr(new WpaPskValidatorPrivate)
{
}

WpaPskValidator::~WpaPskValidator()
{
    delete d_ptr;
}

QValidator::State WpaPskValidator::validate(QString &input, int &) const
{
    static const QRegExp notAscii("[^\\x0000-\\x007F]");
    static const QRegExp hex("^([a-f]|[A-F]|[0-9])*$");
    bool isHex = hex.exactMatch(input);
    if ((input.size() > 63 && !isHex) || (input.size() > 64 && isHex)) {
        if (!d_ptr->lengthBanner) {
            d_ptr->lengthBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_max_char"));
        }
        return Invalid;
    }
    if (input.indexOf(notAscii) != -1) {
        if (!d_ptr->asciiBanner) {
            d_ptr->asciiBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_only_ascii"));
        }
        return Invalid;
    }
    return Acceptable;
}

}
