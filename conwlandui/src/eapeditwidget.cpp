#include "eapeditwidget.h"
#include <propertyeditormanager.h>
#include <simplecheckboxlabel.h>
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class EapEditWidgetPrivate
{
public:
    EapEditWidgetPrivate()
        : policy(0),
          userName(0)
    {
    }

    PropertyEditorManager *manager;
    MLinearLayoutPolicy *policy;
    MWidget *userName;
};

EapEditWidget::EapEditWidget(PropertyEditorManager *manager, MWidget *parent)
    : SimpleFrame(qtTrId("qtn_conn_wpa_eap"), parent),
      d_ptr(new EapEditWidgetPrivate)
{
    d_ptr->manager = manager;
    manager->setButtonGroupLimit(5);
    connect(d_ptr->manager, SIGNAL(propertyChanged(QString)), this, SLOT(propertyChanged(QString)));
    initWidget();
}

EapEditWidget::~EapEditWidget()
{
    delete d_ptr;
    d_ptr = 0;
}

void EapEditWidget::propertyChanged(const QString &property)
{
    if (property == "EAP_use_manual_username") {
        if (d_ptr->manager->propertyValue("EAP_use_manual_username").toBool()) {
            if (d_ptr->policy->indexOf(d_ptr->userName) < 0) {
                d_ptr->policy->insertItem(1, d_ptr->userName);
            }
        } else {
            d_ptr->policy->removeItem(d_ptr->userName);
        }
    }
}

void EapEditWidget::initWidget()
{
    MWidget *widget = new MWidget;
    MLayout *layout = new MLayout(widget);
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    d_ptr->policy = new MLinearLayoutPolicy(layout, Qt::Vertical);

    MButton *button = qobject_cast<MButton *>(d_ptr->manager->createEditor("EAP_use_manual_username", QVariant::Bool));
    button->setViewType(MButton::switchType);
    SimpleCheckBoxLabel *label = new SimpleCheckBoxLabel(button, qtTrId("qtn_conn_manual_user_name"));
    button->setObjectName("ManualUserNameSwitch");
    d_ptr->policy->addItem(label);

    MWidgetController *edit = qobject_cast<MWidgetController *>(d_ptr->manager->createEditor("EAP_manual_username", QVariant::String));
    edit->setStyleName("CommonSingleInputFieldLabeled");
    edit->setObjectName("UserNameEdit");
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_manual_user_name"));
    frame->setContent(edit);

    d_ptr->userName = new MWidget;
    QGraphicsLinearLayout *userNameLayout = new QGraphicsLinearLayout(Qt::Vertical);
    userNameLayout->setContentsMargins(0, 0, 0, 0);
    userNameLayout->setSpacing(0);
    d_ptr->userName->setLayout(userNameLayout);
    MWidgetController *spacer = new MWidgetController;
    spacer->setStyleName("CommonLargeSpacer");
    userNameLayout->addItem(frame);
    userNameLayout->addItem(spacer);
    if (d_ptr->manager->propertyValue("EAP_use_manual_username").toBool()) {
        d_ptr->policy->addItem(d_ptr->userName);
    }

    button = qobject_cast<MButton *>(d_ptr->manager->createEditor("TLS_server_authenticates_client_policy_in_client", QVariant::Bool));
    button->setViewType(MButton::switchType);
    label = new SimpleCheckBoxLabel(button, qtTrId("qtn_conn_require_client_auth"));
    button->setObjectName("RequireAuthenticationSwitch");
    d_ptr->policy->addItem(label);

    setContent(widget);
}

}
