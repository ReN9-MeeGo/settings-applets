#include "mynokiawidget.h"
#include "log.h"
#include "mynokiabusinesslogic.h"
#include "spinnerwidget.h"
#include <MApplication>
#include <MButton>
#include <MLabel>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <MMessageBox>
#include <MSeparator>
#include <QGraphicsLinearLayout>

void MyNokiaWidget::retranslateUi()
{
    if (created) {
        enableToggleButton(logic->simAvailable());
        titleLabel->setText(qtTrId("qtn_myno_title"));
        subscribeLabel->setText(qtTrId("qtn_myno_subscribe"));
        termsButton->setText(qtTrId("qtn_myno_terms_label"));
    }
}

void MyNokiaWidget::enableToggleButton(bool enable)
{
    if (!logic->isSupported()) {
        descriptionLabel->setText(qtTrId("qtn_myno_notavailable"));
        subscribeButton->setEnabled(false);
    } else {
        subscribeButton->setEnabled(enable);
        if (enable) {
            descriptionLabel->setText(qtTrId("qtn_myno_description"));
        } else {
            descriptionLabel->setText(qtTrId("qtn_myno_offline"));
        }
    }
}

MyNokiaWidget::MyNokiaWidget(QGraphicsWidget *parent) :
    DcpWidget(parent),
    titleLabel(0),
    logic(new MyNokiaBusinessLogic),
    descriptionLabel(0),
    subscribeLabel(0),
    subscribeButton(0),
    termsButton(0),
    spinner(0),
    created(false)
{
    createContent();
}

void MyNokiaWidget::createContent()
{
    mainLayout = new MLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);

    MLinearLayoutPolicy *policy = new MLinearLayoutPolicy(mainLayout, Qt::Vertical);
    policy->setContentsMargins(0, 0, 0, 0);
    policy->setSpacing(0);

    titleLabel = addLabel(policy, 0, "CommonHeaderInverted");

    MSeparator *separator = new MSeparator(0, Qt::Horizontal);
    separator->setStyleName("CommonHeaderDividerInverted");
    policy->addItem(separator);

    descriptionLabel = addLabel(policy, "CommonTextFrameInverted", "CommonBodyTextInverted");
    descriptionLabel->setWordWrap(true);

    MWidgetController *panel = new MWidgetController;
    panel->setContentsMargins(0, 0, 0, 0);
    panel->setStyleName("CommonPanelInverted");
    QGraphicsLinearLayout *panelLayout = new QGraphicsLinearLayout(Qt::Horizontal);
    panelLayout->setContentsMargins(0, 0, 0, 0);

    subscribeLabel = new MLabel;
    subscribeLabel->setStyleName("CommonSingleTitleInverted");
    panelLayout->addItem(subscribeLabel);

    subscribeButton = new MButton;
    subscribeButton->setStyleName("CommonRightSwitchInverted");
    subscribeButton->setObjectName("SubscribeButton");
    subscribeButton->setCheckable(true);
    subscribeButton->setChecked(logic->isSubscribed());
    subscribeButton->setViewType(MButton::switchType);
    panelLayout->addItem(subscribeButton);
    panelLayout->setAlignment(subscribeButton, Qt::AlignVCenter);
    connect(subscribeButton, SIGNAL(toggled (bool)), this, SLOT(subscribeButtonToggled (bool)));
    connect(logic, SIGNAL(networkModeChanged (bool)), this, SLOT(enableToggleButton (bool)));
    panel->setLayout(panelLayout);
    policy->addItem(panel);

    termsButton = new MButton;
    termsButton->setObjectName("TermsButton");
    termsButton->setStyleName("CommonSingleButtonInverted");
    connect(termsButton, SIGNAL(clicked ()), this, SLOT(conditionsActivated ()));
    policy->addItem(termsButton);
    policy->setAlignment(termsButton, Qt::AlignCenter);
    policy->addStretch(1);

    setLayout(mainLayout);
    created = true;
    retranslateUi();

    connect(logic, SIGNAL(smsSentFinished (bool)), this, SLOT(smsSent (bool)), Qt::QueuedConnection);
}

MLabel *MyNokiaWidget::addLabel(MLinearLayoutPolicy *policy, const char *frameStyle, const char *labelStyle)
{
    MLabel *label = new MLabel;
    label->setStyleName(labelStyle);
    if (frameStyle) {
        MWidgetController *frame = new MWidgetController;
        frame->setStyleName(frameStyle);
        frame->setContentsMargins(0, 0, 0, 0);
        QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Horizontal);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addItem(label);
        frame->setLayout(layout);
        policy->addItem(frame);
    } else {
        policy->addItem(label);
    }
    return label;
}

void MyNokiaWidget::subscribeButtonToggled(bool state)
{
    DEBUG("Button toggled: %s", LOG_BOOL(state));

    MMessageBox *box = new MMessageBox(qtTrId("qtn_myno_opt_title"), qtTrId("qtn_myno_opt_text"),
                                       M::YesButton | M::NoButton);
    connect(box, SIGNAL(accepted ()), this, SLOT(smsSendingYes ()));
    connect(box, SIGNAL(rejected ()), this, SLOT(smsSendingNo ()));
    box->appear(MApplication::instance()->activeWindow(), MSceneWindow::DestroyWhenDone);
}

void MyNokiaWidget::conditionsActivated()
{
    DEBUG("");

    MMessageBox *box = new MMessageBox(qtTrId("qtn_myno_terms_label"), qtTrId("qtn_myno_terms_text"), M::CloseButton);
    box->appear(MApplication::instance()->activeWindow(), MSceneWindow::DestroyWhenDone);
}

MyNokiaWidget::~MyNokiaWidget()
{
    delete logic;
    logic = 0;
}

void MyNokiaWidget::smsSendingYes()
{
    DEBUG("");
    setBusy(true);
    logic->setSubscribed(subscribeButton->isChecked());
}

void MyNokiaWidget::smsSent(bool success)
{
    DEBUG("success = %s", LOG_BOOL(success));
    subscribeButton->blockSignals(true);
    subscribeButton->setChecked(logic->isSubscribed());
    subscribeButton->blockSignals(false);
    setBusy(false);
}

void MyNokiaWidget::setBusy(bool busy)
{
    if (busy) {
        if (!spinner) {
            spinner = new SpinnerWidget;
        }
        spinner->showIt();
        subscribeButton->setEnabled(false);
        termsButton->setEnabled(false);
    } else {
        termsButton->setEnabled(true);
        subscribeButton->setEnabled(true);
        if (spinner) {
            spinner->hideIt();
            delete spinner;
            spinner = 0;
        }
    }
}

void MyNokiaWidget::smsSendingNo()
{
    DEBUG("");
    subscribeButton->blockSignals(true);
    subscribeButton->setChecked(logic->isSubscribed());
    subscribeButton->blockSignals(false);
}
