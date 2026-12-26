#include "wpsmethodselectionsheet.h"
#include "wifiprotectedsetupprocess.h"
#include <connectionlistitem.h>
#include <dialoghelperwidget.h>
#include <internetaccesspoint.h>
#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MSeparator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class WpsMethodSelectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    WpsMethodSelectionSheetPrivate(WpsMethodSelectionSheet *q, WifiProtectedSetupProcess *process, InternetAccessPoint *iap)
        : QObject(q),
          q_ptr(q),
          process(process),
          iap(iap),
          skipped(false)
    {
    }

    WpsMethodSelectionSheet *q_ptr;
    WifiProtectedSetupProcess *process;
    InternetAccessPoint *iap;
    bool skipped;
    QString name;
};

WpsMethodSelectionSheet::WpsMethodSelectionSheet(WifiProtectedSetupProcess *process, InternetAccessPoint *iap, QString name)
    : d_ptr(new WpsMethodSelectionSheetPrivate(this, process, iap))
{
    d_ptr->name = name;
    setStyleName("Inverted");
    if (!name.isEmpty()) {
        setTitle(qtTrId("qtn_conn_sic_title"));
    }
    setRejectLabel(qtTrId("qtn_comm_cancel"));
    createContent();
}

void WpsMethodSelectionSheet::createContent()
{
    WpsMethodSelectionSheetPrivate *d = d_ptr;
    MWidget *widget = new MWidget;
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setAcceptedMouseButtons(0);
    item->setLabel(d->name);
    item->setTypeImageName("icon-m-common-wlan");
    QString securityImage = d->iap->securityImageName();
    if (!securityImage.isEmpty()) {
        item->setSecurityImageName(securityImage);
    }
    layout->addItem(item);

    MLabel *title = new MLabel(qtTrId("qtn_conn_sic_wps_title"));
    MWidgetController *headerPanel = new MWidgetController;
    headerPanel->setStyleName("CommonGroupHeaderPanel");
    QGraphicsLinearLayout *headerLayout = new QGraphicsLinearLayout(Qt::Horizontal);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(0);
    headerPanel->setLayout(headerLayout);
    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonGroupHeaderDivider");
    separator->setSizePolicy(QSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed));
    headerLayout->addItem(separator);
    title->setStyleName("CommonGroupHeader");
    title->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed));
    headerLayout->addItem(title);
    layout->addItem(headerPanel);

    MLabel *info = new MLabel(qtTrId("qtn_conn_wps_info1"));
    info->setStyleName("CommonBodyText");
    info->setWordWrap(true);
    layout->addItem(info);

    MWidget *buttons = new MWidget;
    MLayout *buttonLayout = new MLayout(buttons);
    buttons->setLayout(buttonLayout);
    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(buttonLayout, Qt::Vertical);

    MButton *button = new MButton(qtTrId("qtn_conn_wps_push_button"));
    button->setStyleName("CommonSingleButton");
    button->setObjectName("NormalMethodButton");
    connect(button, SIGNAL(clicked()), this, SLOT(activatePushButtonMode()));
    policy->addItem(button, Qt::AlignCenter);

    button = new MButton(qtTrId("qtn_conn_wps_pin"));
    button->setStyleName("CommonSingleButton");
    button->setObjectName("PinMethodButton");
    connect(button, SIGNAL(clicked()), this, SLOT(activatePinMode()));
    policy->addItem(button, Qt::AlignCenter);

    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    policy->addItem(spacer);

    info = new MLabel(qtTrId("qtn_conn_wps_info2"));
    info->setWordWrap(true);
    info->setStyleName("CommonBodyTextInverted");
    policy->addItem(info);

    button = new MButton(qtTrId("qtn_conn_wps_skipping"));
    button->setStyleName("CommonSingleButton");
    button->setObjectName("SkipButton");
    connect(button, SIGNAL(clicked()), this, SLOT(skip()));
    policy->addItem(button, Qt::AlignCenter);

    layout->addItem(buttons);
    setContent(new DialogHelperWidget(widget));
}

WpsMethodSelectionSheet::~WpsMethodSelectionSheet()
{
}

void WpsMethodSelectionSheet::activatePinMode()
{
    d_ptr->process->setMethod(WifiProtectedSetupProcess::PinMethod);
    done(true);
}

void WpsMethodSelectionSheet::activatePushButtonMode()
{
    d_ptr->process->setMethod(WifiProtectedSetupProcess::PushButtonMethod);
    done(true);
}

void WpsMethodSelectionSheet::skip()
{
    d_ptr->skipped = true;
    done(true);
}

bool WpsMethodSelectionSheet::isSkipped()
{
    return d_ptr->skipped;
}

}

#include "wpsmethodselectionsheet.moc"
