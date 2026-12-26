#include "usernamepasswordsheet.h"
#include "connectionlistitem.h"
#include "internetaccesspoint.h"
#include "internetaccesspointfactory.h"
#include <dialoghelperwidget.h>
#include <simplecheckboxlabel.h>
#include <simpleframe.h>
#include <MButton>
#include <MGridLayoutPolicy>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MTextEdit>

namespace ConnUi {

class UsernamePasswordSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit UsernamePasswordSheetPrivate(UsernamePasswordSheet *q)
        : QObject(q),
          q_ptr(q),
          factory(0)
    {
    }

    MTextEdit *createEdit()
    {
        MTextEdit *edit = new MTextEdit(MTextEditModel::SingleLine);
        edit->setStyleName("CommonSingleInputFieldLabeled");
        edit->setInputMethodPredictionEnabled(false);
        edit->setInputMethodCorrectionEnabled(false);
        edit->setInputMethodAutoCapitalizationEnabled(false);
        return edit;
    }

    UsernamePasswordSheet *q_ptr;
    InternetAccessPointFactory factory;
    InternetAccessPoint iap;
    MTextEdit *username;
    MTextEdit *password;
    MButton *promptPassword;
};

UsernamePasswordSheet::UsernamePasswordSheet(const InternetAccessPoint &iap)
    : d_ptr(new UsernamePasswordSheetPrivate(this))
{
    setStyleName("Inverted");
    d_ptr->iap = iap;
    setTitle(qtTrId("qtn_conn_sic_title"));
    setAcceptLabel(qtTrId("qtn_conn_connect"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    createContent();
    setAcceptEnabled(true);
}

void UsernamePasswordSheet::createContent()
{
    MWidget *widget = new MWidget;

    QString securityImage = d_ptr->factory.dataSecurityImageName(d_ptr->iap.data());
    QString typeImage = d_ptr->factory.dataImageName(d_ptr->iap.data(), -1);
    ConnectionListItem *item;
    if (securityImage.isEmpty()) {
        if (typeImage.isEmpty()) {
            item = new ConnectionListItem("TextCell", 0);
        } else {
            item = new ConnectionListItem("ImageCell", 0);
        }
    } else {
        item = new ConnectionListItem("ImageCellSecurity", 0);
        item->setSecurityImageName(securityImage);
    }
    if (!typeImage.isEmpty()) {
        item->setTypeImageName(typeImage);
    }
    item->setLabel(d_ptr->iap.name());
    item->setAcceptedMouseButtons(0);

    SimpleFrame *usernameFrame = new SimpleFrame(qtTrId("qtn_conn_username"), widget);
    d_ptr->username = d_ptr->createEdit();
    usernameFrame->setContent(d_ptr->username);

    SimpleFrame *passwordFrame = new SimpleFrame(qtTrId("qtn_conn_password"), widget);
    d_ptr->password = d_ptr->createEdit();
    d_ptr->password->setEchoMode(MTextEditModel::Password);
    passwordFrame->setContent(d_ptr->password);

    d_ptr->promptPassword = new MButton;
    d_ptr->promptPassword->setObjectName("PromptPasswordSwitch");
    d_ptr->promptPassword->setCheckable(true);
    d_ptr->promptPassword->setChecked(true);
    SimpleCheckBoxLabel *promptLabel = new SimpleCheckBoxLabel(d_ptr->promptPassword, qtTrId("qtn_conn_prompt_password"));

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");

    MLayout *layout = new MLayout(widget);
    widget->setLayout(layout);

    MLinearLayoutPolicy *portrait = new MLinearLayoutPolicy(layout, Qt::Vertical);
    portrait->addItem(item);
    portrait->addItem(usernameFrame);
    portrait->addItem(spacer);
    portrait->addItem(promptLabel);
    portrait->addItem(passwordFrame);

    MGridLayoutPolicy *landscape = new MGridLayoutPolicy(layout);
    landscape->addItem(item, 0, 0, 1, 2);
    landscape->addItem(usernameFrame, 1, 0);
    landscape->addItem(passwordFrame, 1, 1);
    landscape->addItem(spacer, 2, 0, 1, 2);
    landscape->addItem(promptLabel, 3, 0, 1, 2);
    usernameFrame->setPreferredWidth(1);
    passwordFrame->setPreferredWidth(1);

    layout->setPortraitPolicy(portrait);
    layout->setLandscapePolicy(landscape);

    setContent(new DialogHelperWidget(widget));
}

UsernamePasswordSheet::~UsernamePasswordSheet()
{
    delete d_ptr;
    d_ptr = 0;
}

void UsernamePasswordSheet::setUsername(const QString &username)
{
    d_ptr->username->setText(username);
}

void UsernamePasswordSheet::setPassword(const QString &password)
{
    d_ptr->password->setText(password);
}

QString UsernamePasswordSheet::username() const
{
    return d_ptr->username->text();
}

QString UsernamePasswordSheet::password() const
{
    return d_ptr->password->text();
}

bool UsernamePasswordSheet::promptPassword() const
{
    return d_ptr->promptPassword->isChecked();
}

void UsernamePasswordSheet::setPromptPassword(bool prompt)
{
    d_ptr->promptPassword->setChecked(prompt);
}

}

#include "usernamepasswordsheet.moc"
