#include "eapgtcresponsesheet.h"
#include <connectionlistitem.h>
#include <dialoghelperwidget.h>
#include <dividerheader.h>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MTextEdit>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class EapGtcResponseSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit EapGtcResponseSheetPrivate(EapGtcResponseSheet *q);

    void createContent();

    MTextEdit *edit;
    ConnectionListItem *item;
    QString challenge;
    QString connectionName;
    EapGtcResponseSheet *q_ptr;
};

EapGtcResponseSheet::EapGtcResponseSheet(const QString &challenge)
    : d_ptr(new EapGtcResponseSheetPrivate(this))
{
    EapGtcResponseSheetPrivate *d = d_ptr;
    setStyleName("Inverted");
    setAcceptLabel(qtTrId("qtn_conn_connect"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    setTitle(qtTrId("qtn_conn_sic_title"));
    d->challenge = challenge;
    d->createContent();
}

void EapGtcResponseSheetPrivate::createContent()
{
    EapGtcResponseSheet *q = q_ptr;
    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout;
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(layout, Qt::Vertical);
    policy->setSpacing(0);

    item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(connectionName);
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);
    policy->addItem(item);

    MWidget *challengeWidget = new MWidget;
    QGraphicsLinearLayout *challengeLayout = new QGraphicsLinearLayout(Qt::Vertical);
    challengeLayout->setContentsMargins(0, 0, 0, 0);
    challengeLayout->setSpacing(0);
    challengeWidget->setLayout(challengeLayout);
    DividerHeader *header = new DividerHeader(qtTrId("qtn_conn_response_title"));
    challengeLayout->addItem(header);
    MLabel *label = new MLabel(challenge);
    label->setStyleName("CommonBodyText");
    label->setWordWrap(true);
    challengeLayout->addItem(label);
    policy->addItem(challengeWidget);

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);

    edit = new MTextEdit;
    edit->setStyleName("CommonSingleInputFieldLabeled");
    edit->setObjectName("ResponseEdit");
    edit->setInputMethodCorrectionEnabled(false);
    edit->setInputMethodPredictionEnabled(false);
    edit->setInputMethodAutoCapitalizationEnabled(false);
    edit->setPrompt(qtTrId("qtn_conn_response"));
    policy->addItem(edit);

    q->setContent(new DialogHelperWidget(widget));
}

EapGtcResponseSheet::~EapGtcResponseSheet()
{
}

QString EapGtcResponseSheet::response() const
{
    return d_ptr->edit->text();
}

void EapGtcResponseSheet::setConnectionName(const QString &name)
{
    EapGtcResponseSheetPrivate *d = d_ptr;
    d->connectionName = name;
    d->item->setLabel(name);
}

QString EapGtcResponseSheet::connectionName() const
{
    return d_ptr->connectionName;
}

EapGtcResponseSheetPrivate::EapGtcResponseSheetPrivate(EapGtcResponseSheet *q)
    : QObject(q),
      edit(0),
      q_ptr(q)
{
}

}

#include "eapgtcresponsesheet.moc"
