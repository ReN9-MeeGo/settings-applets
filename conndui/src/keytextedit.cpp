#include "keytextedit.h"
#include <QApplication>
#include <QClipboard>
#include <QValidator>

namespace ConnUi {

KeyTextEdit::KeyTextEdit(MWidget *parent)
    : MTextEdit(MTextEditModel::SingleLine, "", parent)
{
}

KeyTextEdit::~KeyTextEdit()
{
}

void KeyTextEdit::paste()
{
    QString text = QApplication::clipboard()->text();
    int position = text.length();
    if (validator()->validate(text, position) == QValidator::Acceptable) {
        MTextEdit::paste();
    }
}

}
