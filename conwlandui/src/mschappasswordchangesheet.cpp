#include "mschappasswordchangesheet.h"
#include <connectionlistitem.h>
#include <dividerheader.h>
#include <simpleframe.h>
#include <simpleinformationbanner.h>
#include <MLabel>
#include <MTextEdit>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class MschapPasswordChangeSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit MschapPasswordChangeSheetPrivate(MschapPasswordChangeSheet *q)
        : QObject(q),
          q_ptr(q)
    {
    }

    MTextEdit *createPasswordTextEdit();

public slots:
    void checkCredentials()
    {
        MschapPasswordChangeSheet *q = q_ptr;
        if (oldPassword->text().isEmpty() || newPassword->text().isEmpty() || verifyPassword->text().isEmpty()) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

public:
    MschapPasswordChangeSheet *q_ptr;
    InternetAccessPoint iap;
    QString username;
    QString password;
    MLabel *usernameLabel;
    MTextEdit *oldPassword;
    MTextEdit *newPassword;
    MTextEdit *verifyPassword;
};

void MschapPasswordChangeSheet::done(bool accepted)
{
    if (accepted) {
        QString oldPassword = d_ptr->oldPassword->text();
        if (oldPassword != d_ptr->password) {
            SimpleInformationBanner::show(qtTrId("qtn_conn_error_incorrect_old_password"));
            return;
        }
        QString newPassword = d_ptr->newPassword->text();
        QString verifyPassword = d_ptr->verifyPassword->text();
        if (newPassword != verifyPassword) {
            SimpleInformationBanner::show(qtTrId("qtn_conn_error_password_match"));
            return;
        }
    }
    SimpleSheet::done(accepted);
}

QList<MWidget *> MschapPasswordChangeSheet::configurationWidgets()
{
    QList<MWidget *> widgets;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);
    widgets.append(item);

    MWidgetController *panel = new MWidgetController;
    panel->setStyleName("CommonPanel");
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    panel->setLayout(layout);
    DividerHeader *header = new DividerHeader(qtTrId("qtn_conn_change_msc_title"));
    layout->addItem(header);
    d_ptr->usernameLabel = new MLabel(qtTrId("qtn_conn_username"));
    d_ptr->usernameLabel->setObjectName("UsernameLabel");
    d_ptr->usernameLabel->setStyleName("CommonSingleTitle");
    layout->addItem(d_ptr->usernameLabel);
    widgets.append(panel);

    d_ptr->oldPassword = d_ptr->createPasswordTextEdit();
    d_ptr->oldPassword->setObjectName("OldPasswordEdit");
    QObject::connect(d_ptr->oldPassword, SIGNAL(textChanged()), d_ptr, SLOT(checkCredentials()));
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_password"));
    frame->setContent(d_ptr->oldPassword);
    widgets.append(frame);

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    widgets.append(spacer);

    d_ptr->newPassword = d_ptr->createPasswordTextEdit();
    d_ptr->newPassword->setObjectName("NewPasswordEdit");
    QObject::connect(d_ptr->newPassword, SIGNAL(textChanged()), d_ptr, SLOT(checkCredentials()));
    frame = new SimpleFrame(qtTrId("qtn_conn_new_password"));
    frame->setContent(d_ptr->newPassword);
    widgets.append(frame);

    spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    widgets.append(spacer);

    d_ptr->verifyPassword = d_ptr->createPasswordTextEdit();
    d_ptr->verifyPassword->setObjectName("NewPasswordVerifyEdit");
    QObject::connect(d_ptr->verifyPassword, SIGNAL(textChanged()), d_ptr, SLOT(checkCredentials()));
    frame = new SimpleFrame(qtTrId("qtn_conn_verify_password"));
    frame->setContent(d_ptr->verifyPassword);
    widgets.append(frame);
    return widgets;
}

MTextEdit *MschapPasswordChangeSheetPrivate::createPasswordTextEdit()
{
    MTextEdit *edit = new MTextEdit;
    edit->setStyleName("CommonSingleInputFieldLabeled");
    edit->setEchoMode(MTextEditModel::Password);
    edit->setInputMethodPredictionEnabled(false);
    edit->setInputMethodCorrectionEnabled(false);
    edit->setInputMethodAutoCapitalizationEnabled(false);
    return edit;
}

MschapPasswordChangeSheet::MschapPasswordChangeSheet(const InternetAccessPoint &iap)
    : EasyWlanSheet(iap.name()),
      d_ptr(new MschapPasswordChangeSheetPrivate(this))
{
    setStyleName("Inverted");
    setTitle(qtTrId("qtn_conn_sic_title"));
    d_ptr->iap = iap;
    createContent();
    setAcceptEnabled(false);
}

void MschapPasswordChangeSheet::setUsername(const QString &username)
{
    d_ptr->username = username;
    d_ptr->usernameLabel->setText(qtTrId("qtn_conn_username_username").arg(username));
}

MschapPasswordChangeSheet::~MschapPasswordChangeSheet()
{
    delete d_ptr;
    d_ptr = 0;
}

void MschapPasswordChangeSheet::setPassword(const QString &password)
{
    d_ptr->password = password;
}

InternetAccessPoint MschapPasswordChangeSheet::internetAccessPoint() const
{
    return d_ptr->iap;
}

QString MschapPasswordChangeSheet::newPassword() const
{
    return d_ptr->newPassword->text();
}

QString MschapPasswordChangeSheet::password() const
{
    return d_ptr->password;
}

QString MschapPasswordChangeSheet::username() const
{
    return d_ptr->username;
}

}

#include "mschappasswordchangesheet.moc"
