#include "bluetoothcodepanel.h"
#include <MLabel>
#include <MLocale>
#include <MWidgetCreator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

M_REGISTER_WIDGET_NO_CREATE(BluetoothCodePanel)

BluetoothCodePanel::BluetoothCodePanel(unsigned int code)
{
    MLocale locale;
    QByteArray digits = QByteArray::number(code).leftJustified(6, '0').insert(3, ' ');
    QString text;
    foreach (QChar c, QString::fromUtf8(digits)) {
        if (c.isDigit()) {
            foreach (QChar digit, locale.formatNumber(c.digitValue())) {
                if (digit.isDigit()) {
                    text.append(digit);
                }
            }
        } else {
            text.append(c);
        }
    }
    // left to right, also in a right to left language
    text.insert(0, QChar(0x202a));
    text.append(QChar(0x202c));

    MLabel *infoLabel = new MLabel(qtTrId("qtn_conn_bt_passcode_info"));
    infoLabel->setStyleName("CommonBodyText");
    infoLabel->setAlignment(Qt::AlignLeft);
    infoLabel->setWordWrap(true);

    MLabel *codeLabel = new MLabel(text);
    codeLabel->setStyleName("CommonSingleTitle");
    codeLabel->setAlignment(Qt::AlignCenter);

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    setLayout(layout);

    MWidgetController *codePanel = new MWidgetController;
    codePanel->setStyleName("CommonPanel");
    QGraphicsLinearLayout *codeLayout = new QGraphicsLinearLayout(Qt::Vertical);
    codeLayout->setContentsMargins(0, 0, 0, 0);
    codeLayout->setSpacing(0);
    codeLayout->addItem(codeLabel);
    codePanel->setLayout(codeLayout);

    layout->addItem(infoLabel);
    layout->addItem(codePanel);
    setLayout(layout);
}

}
