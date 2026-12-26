#include "bluetoothpincodesheet.h"
#include "bluetoothtrustpanel.h"
#include "dialoghelperwidget.h"
#include "simpleframe.h"
#include "simpleinformationbanner.h"
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MLocale>

namespace ConnUi {

class BluetoothPinCodeSheetPrivate : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    BluetoothPinCodeSheetPrivate(BluetoothPinCodeSheet *sheet)
        : QObject(sheet),
          q_ptr(sheet)
    {
    }

public slots:
    void pinCodeChanged()
    {
        Q_Q(BluetoothPinCodeSheet);
        if (pinCodeEdit->text().isEmpty()) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

private:
    Q_DECLARE_PUBLIC(BluetoothPinCodeSheet)

public:
    BluetoothPinCodeSheet *q_ptr;    // 0x8
    BluetoothPinCodeEdit *pinCodeEdit;    // 0xc
    BluetoothTrustPanel *trustPanel;    // 0x10
    QString name;    // 0x14
    BluetoothPinCodeEdit::BluetoothPasskeyType type;    // 0x18
    bool readOnly;    // 0x1c
};

// digits of the locale instead of latin ones
static QString toLocalizedDigits(const QString &text)
{
    MLocale locale;
    QString result;
    foreach (QChar c, text) {
        if (c.isDigit()) {
            foreach (QChar digit, locale.formatNumber(c.digitValue())) {
                if (digit.isDigit()) {
                    result.append(digit);
                }
            }
        } else {
            result.append(c);
        }
    }
    return result;
}

static QString toLatinDigits(const QString &text)
{
    MLocale locale;
    QString result(text);
    for (int i = 0; i < result.length(); i++) {
        QChar c = result.at(i);
        if (c.isDigit() && c.unicode() > 0xff) {
            QString digit = QByteArray::number(locale.toShort(QString(c)));
            result.replace(i, 1, digit);
        } else if (!c.isDigit() && !c.isLetter()) {
            result.remove(i, 1);
            i--;
        }
    }
    return result;
}

BluetoothPinCodeSheet::BluetoothPinCodeSheet(QString name, BluetoothPinCodeEdit::BluetoothPasskeyType type)
    : d_ptr(new BluetoothPinCodeSheetPrivate(this))
{
    Q_D(BluetoothPinCodeSheet);
    setStyleName("Inverted");
    d->name = name;
    d->type = type;
    d->readOnly = false;
    setTitle(qtTrId("qtn_conn_bt_pair_with").arg(name));
    setAcceptLabel(qtTrId("qtn_conn_bt_pair"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    createContent();
    d->pinCodeChanged();
}

void BluetoothPinCodeSheet::done(bool accepted)
{
    if (d_ptr->readOnly) {
        if (accepted) {
            SimpleInformationBanner::show(qtTrId("qtn_conn_bt_pairing_ongoing"), "icon-m-bluetooth");
            return;
        }
    } else if (accepted && !d_ptr->pinCodeEdit->validateInput()) {
        return;
    }
    SimpleSheet::done(accepted);
}

void BluetoothPinCodeSheet::createContent()
{
    MWidget *content = new MWidget;
    d_ptr->pinCodeEdit = new BluetoothPinCodeEdit(d_ptr->type, 0);
    d_ptr->pinCodeEdit->setStyleName("CommonSingleInputFieldLabeled");
    d_ptr->pinCodeEdit->setObjectName("BluetoothPinCodeEdit");
    connect(d_ptr->pinCodeEdit, SIGNAL(textChanged()), d_ptr, SLOT(pinCodeChanged()));
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_bt_passcode"));
    frame->setContent(d_ptr->pinCodeEdit);
    d_ptr->trustPanel = new BluetoothTrustPanel(true);

    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    content->setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);
    policy->addItem(frame);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);
    policy->addItem(d_ptr->trustPanel);
    setContent(new DialogHelperWidget(content));
}

QString BluetoothPinCodeSheet::pinCode() const
{
    return toLatinDigits(d_ptr->pinCodeEdit->text());
}

// NONMATCHING: three spill slots in another order (bisim equal)
void BluetoothPinCodeSheet::setPinCode(const QString &pinCode)
{
    d_ptr->pinCodeEdit->setText(toLocalizedDigits(pinCode));
}

BluetoothPinCodeSheet::~BluetoothPinCodeSheet()
{
}

bool BluetoothPinCodeSheet::isTrusted() const
{
    return d_ptr->trustPanel->isTrusted();
}

void BluetoothPinCodeSheet::setReadOnly(bool readOnly)
{
    d_ptr->readOnly = readOnly;
    d_ptr->pinCodeEdit->setReadOnly(readOnly);
    d_ptr->trustPanel->setEnabled(!readOnly);
}

}

#include "bluetoothpincodesheet.moc"
