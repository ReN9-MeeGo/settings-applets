#include "ssidtextedit.h"
#include "ssidvalidator.h"
#include <simpleinformationbanner.h>
#include <QTextDocument>

namespace ConnUi {

SSIDTextEdit::SSIDTextEdit(MWidget *parent)
    : KeyTextEdit(parent)
{
    setInputMethodPredictionEnabled(false);
    setInputMethodCorrectionEnabled(false);
    setInputMethodAutoCapitalizationEnabled(false);
    setValidator(new SSIDValidator(this));
}

SSIDTextEdit::~SSIDTextEdit()
{
}

bool SSIDTextEdit::validateKey() const
{
    QString text = document()->toPlainText();
    if (text.size() <= 0) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_enter_ssid"));
        return false;
    }
    return true;
}

}
