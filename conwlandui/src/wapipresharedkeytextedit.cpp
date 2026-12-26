#include "wapipresharedkeytextedit.h"
#include "wapipskvalidator.h"
#include <simpleinformationbanner.h>

namespace ConnUi {

class WapiPresharedKeyTextEditPrivate
{
public:
    enum Mode { AsciiMode, HexMode };

    Mode mode;
};

WapiPresharedKeyTextEdit::WapiPresharedKeyTextEdit(MWidget *parent)
    : KeyTextEdit(parent),
      d_ptr(new WapiPresharedKeyTextEditPrivate)
{
    d_ptr->mode = WapiPresharedKeyTextEditPrivate::AsciiMode;
    setInputMethodPredictionEnabled(false);
    setInputMethodCorrectionEnabled(false);
    setInputMethodAutoCapitalizationEnabled(false);
    setEchoMode(MTextEditModel::Password);
    setValidator(new WapiPskValidator(this, 0));
}

bool WapiPresharedKeyTextEdit::validateKey() const
{
    return true;
}

WapiPresharedKeyTextEdit::~WapiPresharedKeyTextEdit()
{
    delete d_ptr;
}

void WapiPresharedKeyTextEdit::setHexMode()
{
    if (d_ptr->mode != WapiPresharedKeyTextEditPrivate::HexMode) {
        d_ptr->mode = WapiPresharedKeyTextEditPrivate::HexMode;
    }
}

void WapiPresharedKeyTextEdit::setAsciiMode()
{
    if (d_ptr->mode != WapiPresharedKeyTextEditPrivate::AsciiMode) {
        d_ptr->mode = WapiPresharedKeyTextEditPrivate::AsciiMode;
    }
}

bool WapiPresharedKeyTextEdit::isHexMode() const
{
    return d_ptr->mode == WapiPresharedKeyTextEditPrivate::HexMode;
}

}
