#include "wapipskvalidator.h"
#include "wapipresharedkeytextedit.h"
#include <simpleinformationbanner.h>
#include <QPointer>
#include <QRegExp>

namespace ConnUi {

class WapiPskValidatorPrivate
{
public:
    explicit WapiPskValidatorPrivate(WapiPresharedKeyTextEdit *edit)
        : edit(edit)
    {
    }

    WapiPresharedKeyTextEdit *edit;
    QPointer<SimpleInformationBanner> lengthBanner;
    QPointer<SimpleInformationBanner> asciiBanner;
};

WapiPskValidator::WapiPskValidator(WapiPresharedKeyTextEdit *edit, QObject *parent)
    : QValidator(parent),
      d_ptr(new WapiPskValidatorPrivate(edit))
{
}

WapiPskValidator::~WapiPskValidator()
{
    delete d_ptr;
}

QValidator::State WapiPskValidator::validate(QString &input, int &) const
{
    WapiPskValidatorPrivate *d = d_ptr;
    static const QRegExp notAscii("[^\\x0000-\\x007F]");
    static const QRegExp hex("^([a-f]|[A-F]|[0-9])*$");
    if (input.size() > 64) {
        if (!d->lengthBanner) {
            d->lengthBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_max_char"));
        }
        return Invalid;
    }
    if (d_ptr->edit->isHexMode()) {
        if (!hex.exactMatch(input)) {
            return Invalid;
        }
    } else if (input.contains(notAscii)) {
        if (!d->asciiBanner) {
            d->asciiBanner = SimpleInformationBanner::show(qtTrId("qtn_conn_error_only_ascii"));
        }
        return Invalid;
    }
    return Acceptable;
}

}
