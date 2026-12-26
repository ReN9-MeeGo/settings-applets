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
    if (!(key.size() == 5 || key.size() == 10 || key.size() == 13 || key.size() == 26)) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_invalid_wep_length"));
        return false;
    }
    if ((key.size() == 10 || key.size() == 26) && key.contains(notHex)) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_invalid_chars_wep"));
        return false;
    }
    return true;
}

}
