#include "headerpanel.h"
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>

namespace ConnUi {

class HeaderPanelPrivate
{
public:
    HeaderPanelPrivate(HeaderPanel *q);

    MLabel *label;
    MSeparator *separator;    // 0x4
    HeaderPanel *q_ptr;    // 0x8
};

HeaderPanel::HeaderPanel(QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new HeaderPanelPrivate(this))
{
}

HeaderPanel::HeaderPanel(const QString &text, QGraphicsItem *parent)
    : MWidgetController(parent),
      d_ptr(new HeaderPanelPrivate(this))
{
    d_ptr->label->setText(text);
}

HeaderPanel::~HeaderPanel()
{
    delete d_ptr;
}

void HeaderPanel::setText(const QString &text)
{
    d_ptr->label->setText(text);
}

QString HeaderPanel::text() const
{
    return d_ptr->label->text();
}

HeaderPanelPrivate::HeaderPanelPrivate(HeaderPanel *q)
    : q_ptr(q)
{
    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical, q);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    label = new MLabel("");
    label->setTextElide(true);
    label->setStyleName("CommonHeader");
    separator = new MSeparator;
    separator->setStyleName("CommonHeaderDivider");
    layout->addItem(label);
    layout->addItem(separator);
}

}
