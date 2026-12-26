#include "easywlansheet.h"
#include <dialoghelperwidget.h>
#include <MLayout>
#include <MLinearLayoutPolicy>

namespace ConnUi {

class EasyWlanSheetPrivate
{
public:
    QString ssid;
    MLayout *layout;
    MLinearLayoutPolicy *policy;
};

QList<MWidget *> EasyWlanSheet::configurationWidgets()
{
    return QList<MWidget *>();
}

EasyWlanSheet::~EasyWlanSheet()
{
    delete d_ptr;
}

QString EasyWlanSheet::ssid() const
{
    return d_ptr->ssid;
}

void EasyWlanSheet::createContent()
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
    setContent(new DialogHelperWidget(widget));
}

EasyWlanSheet::EasyWlanSheet(const QString &ssid)
    : d_ptr(new EasyWlanSheetPrivate)
{
    setTitle(qtTrId("qtn_conn_sic_title"));
    d_ptr->ssid = ssid;
    d_ptr->layout = 0;
    d_ptr->policy = 0;
    setAcceptLabel(qtTrId("qtn_conn_connect"));
    setRejectLabel(qtTrId("qtn_comm_cancel"));
}

void EasyWlanSheet::addItem(QGraphicsWidget *item)
{
    if (!d_ptr->policy) {
        createContent();
    }
    d_ptr->policy->addItem(item);
}

void EasyWlanSheet::deleteItem(QGraphicsWidget *item)
{
    if (d_ptr->layout) {
        d_ptr->layout->animatedDeleteItem(item);
    }
}

}
