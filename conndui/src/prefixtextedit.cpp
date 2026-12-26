#include "prefixtextedit.h"
#include <MLabel>
#include <mlabelstyle.h>
#include <mtexteditstyle.h>
#include <MTheme>
#include <QTextBlockFormat>
#include <QTextCursor>
#include <QTextDocument>

namespace ConnUi {

class PrefixTextEditPrivate : public QObject
{
    Q_OBJECT

public:
    PrefixTextEditPrivate(PrefixTextEdit *q) : q_ptr(q), label(0), margin(0) {}

    PrefixTextEdit *q_ptr;    // 0x8
    MLabel *label;    // 0xc
    int margin;    // 0x10

public slots:
    void updateTextLeftMargin()
    {
        PrefixTextEdit *q = q_ptr;
        if (!label) {
            return;
        }
        QSizeF size = label->sizeHint(Qt::PreferredSize, QSizeF(-1, -1));
        QTextCursor cursor(q->document());
        cursor.setPosition(0);
        QTextBlockFormat format = cursor.blockFormat();
        format.setTextIndent(size.width() + margin - q->style()->paddingLeft());
        cursor.setBlockFormat(format);
    }
};

PrefixTextEdit::PrefixTextEdit(QGraphicsItem *parent)
    : MTextEdit(MTextEditModel::SingleLine, QString(), parent),
      d_ptr(new PrefixTextEditPrivate(this))
{
    connect(this, SIGNAL(gainedFocus(Qt::FocusReason)), d_ptr, SLOT(updateTextLeftMargin()));
    connect(this, SIGNAL(textChanged()), d_ptr, SLOT(updateTextLeftMargin()));
}

PrefixTextEdit::~PrefixTextEdit()
{
    delete d_ptr;
}

void PrefixTextEdit::setPrefix(const QString &prefix)
{
    PrefixTextEditPrivate *d = d_ptr;
    if (!d->label) {
        const MLabelStyle *inputStyle =
            static_cast<const MLabelStyle *>(MTheme::style("MLabelStyle", "CommonInputFieldText"));
        const MLabelStyle *labelStyle = static_cast<const MLabelStyle *>(MTheme::style("MLabelStyle", ""));
        d->margin = inputStyle->marginLeft() - labelStyle->marginLeft();
        d->label = new MLabel(this);
        d->label->setColor(QColor(0xb8, 0xb8, 0xb8));
        d->label->setEnabled(false);
        d->label->setAlignment(Qt::AlignRight | Qt::AlignTop);
        d->label->setPos(d->margin + style()->paddingLeft(),
                         style()->paddingTop() + 2 - labelStyle->marginTop());
        d->label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    }
    d->label->setText(prefix);
    d->updateTextLeftMargin();
}

QString PrefixTextEdit::prefix() const
{
    if (d_ptr->label) {
        return d_ptr->label->text();
    }
    return QString();
}

}

#include "prefixtextedit.moc"
