#include "wpapsktextedit.h"
#include "wpapskvalidator.h"
#include <simpleinformationbanner.h>
#include <QTextDocument>

namespace ConnUi {

WpaPskTextEdit::WpaPskTextEdit(MWidget *parent)
    : KeyTextEdit(parent)
{
    setInputMethodPredictionEnabled(false);
    setInputMethodCorrectionEnabled(false);
    setInputMethodAutoCapitalizationEnabled(false);
    setEchoMode(MTextEditModel::Password);
    setValidator(new WpaPskValidator(this));
}

WpaPskTextEdit::~WpaPskTextEdit()
{
}

bool WpaPskTextEdit::validateKey() const
{
    QString text = document()->toPlainText();
    if (text.size() < 8) {
        SimpleInformationBanner::show(qtTrId("qtn_conn_error_at_least_8_chars"));
        return false;
    }
    return true;
}

}
