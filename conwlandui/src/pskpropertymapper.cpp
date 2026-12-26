#include "pskpropertymapper.h"
#include <MTextEdit>
#include <QStringList>
#include <QVariant>

namespace ConnUi {

class PskPropertyMapperPrivate
{
public:
    MTextEdit *edit;
};

PskPropertyMapper::PskPropertyMapper(MTextEdit *edit)
    : d_ptr(new PskPropertyMapperPrivate)
{
    d_ptr->edit = edit;
}

PskPropertyMapper::~PskPropertyMapper()
{
    delete d_ptr;
}

QStringList PskPropertyMapper::invalidKeys() const
{
    QStringList keys;
    if (d_ptr->edit->text().size() == 64) {
        keys << "EAP_wpa_preshared_passphrase";
    } else {
        keys << "EAP_wpa_preshared_key";
    }
    return keys;
}

QString PskPropertyMapper::key() const
{
    if (d_ptr->edit->text().size() == 64) {
        return "EAP_wpa_preshared_key";
    }
    return "EAP_wpa_preshared_passphrase";
}

QVariant PskPropertyMapper::value() const
{
    QString text = d_ptr->edit->text();
    if (text.size() == 64) {
        QByteArray key = QByteArray::fromHex(text.toAscii());
        return key;
    }
    return text;
}

}
