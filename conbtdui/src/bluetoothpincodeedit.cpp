#include "bluetoothpincodeedit.h"
#include "bluetoothpincodevalidator.h"
#include "simpleinformationbanner.h"
#include <QTextDocument>

namespace ConnUi {

struct BluetoothPinCodeEditPrivate
{
    BluetoothPinCodeEdit::BluetoothPasskeyType type;
};

bool BluetoothPinCodeEdit::validateInput()
{
    QString text = document()->toPlainText();
    if (text.isEmpty()) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_bt_at_least_one_char"));
        return false;
    }
    return true;
}

BluetoothPinCodeEdit::BluetoothPinCodeEdit(BluetoothPasskeyType type, MWidget *parent)
    : MTextEdit(MTextEditModel::SingleLine, "", parent),
      d_ptr(new BluetoothPinCodeEditPrivate)
{
    d_ptr->type = type;
    if (type == NumericPasskey) {
        setContentType(M::NumberContentType);
    }
    setInputMethodCorrectionEnabled(false);
    setInputMethodAutoCapitalizationEnabled(false);
    setInputMethodPredictionEnabled(false);
    setValidator(new BluetoothPinCodeValidator(type, this));
}

BluetoothPinCodeEdit::~BluetoothPinCodeEdit()
{
    delete d_ptr;
}

}
