#include "wepkeytextedit.h"
#include "wepkeyvalidator.h"
#include <simpleinformationbanner.h>
#include <QRegExp>
#include <QTextDocument>

namespace ConnUi {

WepKeyTextEdit::WepKeyTextEdit(MWidget *parent)
    : KeyTextEdit(parent)
{
    setInputMethodPredictionEnabled(false);
    setInputMethodCorrectionEnabled(false);
    setInputMethodAutoCapitalizationEnabled(false);
    setEchoMode(MTextEditModel::Password);
    setValidator(new WepKeyValidator(this));
}

WepKeyTextEdit::~WepKeyTextEdit()
{
}

bool WepKeyTextEdit::validateKey()
{
    static const QRegExp notHex("[^0-9a-fA-F]");
    QString key = document()->toPlainText();
    switch (key.size()) {
    case 5:
    case 13:
        return true;
    case 10:
    case 26:
        if (key.indexOf(notHex) != -1) {
            SimpleInformationBanner::show(qtTrId("qtn_conn_error_invalid_chars_wep"));
            return false;
        }
        return true;
    default:
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_invalid_wep_length"));
        return false;
    }
}

}
