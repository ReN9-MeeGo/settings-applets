#include "wapipskpropertymapper.h"
#include "wapipresharedkeytextedit.h"
#include <QStringList>
#include <QVariant>

namespace ConnUi {

class WapiPskPropertyMapperPrivate
{
public:
    WapiPresharedKeyTextEdit *edit;
};

WapiPskPropertyMapper::WapiPskPropertyMapper(WapiPresharedKeyTextEdit *edit)
    : d_ptr(new WapiPskPropertyMapperPrivate)
{
    d_ptr->edit = edit;
}

WapiPskPropertyMapper::~WapiPskPropertyMapper()
{
    delete d_ptr;
}

QString WapiPskPropertyMapper::key() const
{
    return "EAP_wpa_preshared_key";
}

QVariant WapiPskPropertyMapper::value() const
{
    QString text = d_ptr->edit->text();
    if (d_ptr->edit->isHexMode()) {
        QByteArray key = QByteArray::fromHex(text.toAscii());
        return key;
    } else {
        QByteArray key = text.toAscii();
        return key;
    }
}

QStringList WapiPskPropertyMapper::invalidKeys() const
{
    return QStringList();
}

}
