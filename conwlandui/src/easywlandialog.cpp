#include "easywlandialog.h"
#include <dialoghelperwidget.h>
#include <MButton>
#include <MLayout>
#include <MLinearLayoutPolicy>

namespace ConnUi {

class EasyWlanDialogPrivate
{
public:
    QString ssid;
    MLayout *layout;
    MLinearLayoutPolicy *policy;
};

EasyWlanDialog::~EasyWlanDialog()
{
    delete d_ptr;
}

QList<MWidget *> EasyWlanDialog::configurationWidgets()
{
    return QList<MWidget *>();
}

EasyWlanDialog::EasyWlanDialog(const QString &ssid, QGraphicsItem *parent)
    : MDialog(QString(), M::OkButton),
      d_ptr(new EasyWlanDialogPrivate)
{
    if (!ssid.isEmpty()) {
        setTitle(qtTrId("qtn_conn_connect_to_dialog_title").arg(ssid));
    }
    d_ptr->ssid = ssid;
    d_ptr->layout = 0;
    d_ptr->policy = 0;
    if (parent) {
        setParentItem(parent);
    }
    button(M::OkButton)->setText(qtTrId("qtn_conn_connect"));
}

QString EasyWlanDialog::ssid() const
{
    return d_ptr->ssid;
}

void EasyWlanDialog::createContent()
{
    MWidget *widget = new MWidget;
    d_ptr->layout = new MLayout(widget);
    widget->setLayout(d_ptr->layout);
    d_ptr->policy = new MLinearLayoutPolicy(d_ptr->layout, Qt::Vertical);
    d_ptr->policy->setContentsMargins(0, 0, 0, 0);
    d_ptr->policy->setSpacing(0);
    QList<MWidget *> widgets = configurationWidgets();
    foreach (MWidget *item, widgets) {
        d_ptr->policy->addItem(item);
    }
    setCentralWidget(new DialogHelperWidget(widget));
}

void EasyWlanDialog::addItem(QGraphicsWidget *item)
{
    if (!d_ptr->policy) {
        createContent();
    }
    d_ptr->policy->addItem(item);
}

void EasyWlanDialog::deleteItem(QGraphicsWidget *item)
{
    if (d_ptr->layout) {
        d_ptr->layout->animatedDeleteItem(item);
    }
}

}
